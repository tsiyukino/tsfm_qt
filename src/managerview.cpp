#include "managerview.h"
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QBuffer>
#include <QPixmap>
#include <QMouseEvent>
#include <QDialog>
#include <QDialogButtonBox>
#include <QPainter>
#include <QStyleOption>

// ============================================================================
// CategoryTreeWidget Implementation
// ============================================================================

CategoryTreeWidget::CategoryTreeWidget(QWidget *parent)
    : QTreeWidget(parent)
{
    setHeaderHidden(true);
    setSelectionMode(QAbstractItemView::SingleSelection);
    setIndentation(20);
    setAnimated(true);
    
    setStyleSheet(
        "QTreeWidget {"
        "    background-color: transparent;"
        "    border: none;"
        "    outline: none;"
        "    padding: 8px;"
        "}"
        "QTreeWidget::item {"
        "    padding: 8px 12px;"
        "    border-radius: 6px;"
        "    color: #666666;"
        "    margin-bottom: 2px;"
        "}"
        "QTreeWidget::item:hover {"
        "    background-color: rgba(103, 126, 234, 0.08);"
        "    color: #333333;"
        "}"
        "QTreeWidget::item:selected {"
        "    background-color: rgba(103, 126, 234, 0.15);"
        "    color: #667eea;"
        "    font-weight: 500;"
        "}"
        "QTreeWidget::branch {"
        "    background: transparent;"
        "}"
        "QTreeWidget::branch:has-children:closed {"
        "    image: url(:/icons/chevron-right.svg);"  // Closed folder
        "}"
        "QTreeWidget::branch:has-children:open {"
        "    image: url(:/icons/chevron-down.svg);"  // Open folder
        "}"
    );
    
    connect(this, &QTreeWidget::itemClicked, this, &CategoryTreeWidget::onItemClicked);
}

void CategoryTreeWidget::loadCategories(const QVector<Category> &categories)
{
    clear();
    
    for (const Category &cat : categories) {
        if (!cat.parent_id.has_value()) {
            buildTree(categories, cat.id, nullptr);
            break;
        }
    }
    
    expandAll();
}

void CategoryTreeWidget::buildTree(const QVector<Category> &categories, qint64 parentId, QTreeWidgetItem *parentItem)
{
    for (const Category &cat : categories) {
        if (cat.id == parentId) {
            QTreeWidgetItem *item;
            if (parentItem) {
                item = new QTreeWidgetItem(parentItem);
            } else {
                item = new QTreeWidgetItem(this);
            }
            
            // Use folder icon from SVG
            item->setIcon(0, QIcon(":/icons/folder.svg"));
            item->setText(0, cat.name);
            item->setData(0, Qt::UserRole, cat.id);
            
            for (const Category &child : categories) {
                if (child.parent_id.has_value() && child.parent_id.value() == cat.id) {
                    buildTree(categories, child.id, item);
                }
            }
        }
    }
}

qint64 CategoryTreeWidget::getSelectedCategoryId() const
{
    QTreeWidgetItem *item = currentItem();
    if (item) {
        return item->data(0, Qt::UserRole).toLongLong();
    }
    return -1;
}

void CategoryTreeWidget::selectCategory(qint64 categoryId)
{
    QTreeWidgetItem *item = findItemById(categoryId);
    if (item) {
        setCurrentItem(item);
    }
}

QTreeWidgetItem* CategoryTreeWidget::findItemById(qint64 id, QTreeWidgetItem *parent)
{
    if (!parent) {
        for (int i = 0; i < topLevelItemCount(); ++i) {
            QTreeWidgetItem *item = topLevelItem(i);
            if (item->data(0, Qt::UserRole).toLongLong() == id) {
                return item;
            }
            QTreeWidgetItem *found = findItemById(id, item);
            if (found) return found;
        }
    } else {
        for (int i = 0; i < parent->childCount(); ++i) {
            QTreeWidgetItem *item = parent->child(i);
            if (item->data(0, Qt::UserRole).toLongLong() == id) {
                return item;
            }
            QTreeWidgetItem *found = findItemById(id, item);
            if (found) return found;
        }
    }
    return nullptr;
}

void CategoryTreeWidget::onItemClicked(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column);
    if (item) {
        emit categorySelected(item->data(0, Qt::UserRole).toLongLong());
    }
}

// ============================================================================
// FileItem Implementation - FIXED overlapping and styling issues
// ============================================================================

FileItem::FileItem(const Mod &mod, QWidget *parent)
    : QFrame(parent)
    , m_mod(mod)
    , m_selected(false)
    , m_hovered(false)
{
    setupUI();
}

void FileItem::setupUI()
{
    setFixedHeight(Style::FILE_ITEM_HEIGHT);
    setCursor(Qt::PointingHandCursor);
    setFrameShape(QFrame::StyledPanel);
    
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(12, 8, 12, 8);
    mainLayout->setSpacing(12);
    
    // Checkbox - FIXED: proper size with equal borders
    m_checkbox = new QCheckBox(this);
    m_checkbox->setFixedSize(Style::CHECKBOX_SIZE, Style::CHECKBOX_SIZE);
    m_checkbox->setStyleSheet(
        "QCheckBox {"
        "    spacing: 0px;"
        "}"
        "QCheckBox::indicator {"
        "    width: 16px;"
        "    height: 16px;"
        "    border: 2px solid rgba(0, 0, 0, 0.3);"
        "    border-radius: 3px;"
        "    background: white;"
        "}"
        "QCheckBox::indicator:hover {"
        "    border-color: #667eea;"
        "}"
        "QCheckBox::indicator:checked {"
        "    background: #667eea;"
        "    border-color: #667eea;"
        "    image: url(:/icons/check.svg);"  // Checkmark icon
        "}"
    );
    connect(m_checkbox, &QCheckBox::toggled, this, [this](bool checked) {
        emit checkStateChanged(m_mod.id, checked);
    });
    mainLayout->addWidget(m_checkbox);
    
    // File info
    QVBoxLayout *infoLayout = new QVBoxLayout();
    infoLayout->setSpacing(4);
    infoLayout->setContentsMargins(0, 0, 0, 0);
    
    m_nameLabel = new QLabel(m_mod.name, this);
    m_nameLabel->setStyleSheet(
        "font-weight: 500;"
        "color: #333333;"
        "font-size: 14px;"
        "background: transparent;"
    );
    infoLayout->addWidget(m_nameLabel);
    
    m_pathLabel = new QLabel(m_mod.name, this);
    m_pathLabel->setStyleSheet(
        "font-size: 11px;"
        "color: #888888;"
        "background: transparent;"
    );
    QFontMetrics metrics(m_pathLabel->font());
    m_pathLabel->setText(metrics.elidedText(m_mod.name, Qt::ElideRight, 300));
    infoLayout->addWidget(m_pathLabel);
    
    // Tags - FIXED: round corners with pure colors
    if (!m_mod.tags.isEmpty()) {
        m_tagsContainer = new QWidget(this);
        m_tagsContainer->setStyleSheet("background: transparent;");
        QHBoxLayout *tagsLayout = new QHBoxLayout(m_tagsContainer);
        tagsLayout->setContentsMargins(0, 4, 0, 0);
        tagsLayout->setSpacing(4);
        
        // Use different colors for tags
        QStringList tagColors = {"#667eea", "#27ae60", "#e74c3c", "#f39c12", "#9b59b6"};
        
        for (int i = 0; i < m_mod.tags.size(); ++i) {
            QLabel *tagLabel = new QLabel(m_mod.tags[i], m_tagsContainer);
            tagLabel->setStyleSheet(
                "background-color: " + tagColors[i % tagColors.size()] + ";"
                "color: white;"
                "padding: 2px 8px;"
                "border-radius: 10px;"  // FIXED: round corners
                "font-size: 10px;"
                "font-weight: 500;"
            );
            tagsLayout->addWidget(tagLabel);
        }
        tagsLayout->addStretch();
        
        infoLayout->addWidget(m_tagsContainer);
    }
    
    mainLayout->addLayout(infoLayout, 1);
    
    // Status badge - FIXED: round corners
    m_statusBadge = new QLabel(m_mod.enabled ? "ENABLED" : "DISABLED", this);
    m_statusBadge->setAlignment(Qt::AlignCenter);
    m_statusBadge->setFixedHeight(22);
    m_statusBadge->setStyleSheet(QString(
        "padding: 4px 12px;"
        "border-radius: 11px;"  // FIXED: fully round
        "font-size: 10px;"
        "font-weight: 600;"
        "letter-spacing: 0.5px;"
        "background-color: %1;"
        "color: white;"
    ).arg(m_mod.enabled ? Style::ENABLED_GREEN : "#764ba2"));
    mainLayout->addWidget(m_statusBadge);
    
    updateStyle();
}

void FileItem::paintEvent(QPaintEvent *event)
{
    QStyleOption opt;
    opt.initFrom(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
}

bool FileItem::isChecked() const
{
    return m_checkbox->isChecked();
}

void FileItem::setChecked(bool checked)
{
    m_checkbox->blockSignals(true);
    m_checkbox->setChecked(checked);
    m_checkbox->blockSignals(false);
    updateStyle();
}

void FileItem::setSelected(bool selected)
{
    m_selected = selected;
    updateStyle();
}

void FileItem::updateContent(const Mod &mod)
{
    m_mod = mod;
    m_nameLabel->setText(mod.name);
    
    QFontMetrics metrics(m_pathLabel->font());
    m_pathLabel->setText(metrics.elidedText(mod.name, Qt::ElideRight, 300));
    
    m_statusBadge->setText(mod.enabled ? "ENABLED" : "DISABLED");
    m_statusBadge->setStyleSheet(QString(
        "padding: 4px 12px;"
        "border-radius: 11px;"
        "font-size: 10px;"
        "font-weight: 600;"
        "letter-spacing: 0.5px;"
        "background-color: %1;"
        "color: white;"
    ).arg(mod.enabled ? Style::ENABLED_GREEN : "#764ba2"));
    
    updateStyle();
}

void FileItem::updateStyle()
{
    QString bgColor = "rgba(255, 255, 255, 0.5)";
    QString borderColor = "rgba(0, 0, 0, 0.1)";
    
    if (m_checkbox->isChecked()) {
        bgColor = "rgba(103, 126, 234, 0.15)";
        borderColor = "#667eea";
    } else if (m_selected) {
        bgColor = "rgba(103, 126, 234, 0.1)";
        borderColor = "#667eea";
    } else if (m_hovered) {
        bgColor = "rgba(255, 255, 255, 0.8)";
        borderColor = "#667eea";
    }
    
    setStyleSheet(QString(
        "FileItem {"
        "    background-color: %1;"
        "    border: 1px solid %2;"
        "    border-radius: 6px;"
        "}"
    ).arg(bgColor, borderColor));
}

void FileItem::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QRect checkboxRect = m_checkbox->geometry();
        if (!checkboxRect.contains(event->pos())) {
            emit clicked(m_mod.id);
        }
    }
    QFrame::mousePressEvent(event);
}

void FileItem::enterEvent(QEnterEvent *event)
{
    m_hovered = true;
    updateStyle();
    QFrame::enterEvent(event);
}

void FileItem::leaveEvent(QEvent *event)
{
    m_hovered = false;
    updateStyle();
    QFrame::leaveEvent(event);
}

// ============================================================================
// FileListWidget Implementation - FIXED search bar and checkbox issues
// ============================================================================

FileListWidget::FileListWidget(QWidget *parent)
    : QWidget(parent)
    , m_currentCategoryId(-1)
    , m_currentFileId(-1)
    , m_updatingCheckboxes(false)
{
    setupUI();
}

void FileListWidget::setupUI()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
    
    // Search bar - FIXED: proper height and centered elements
    m_searchContainer = new QWidget(this);
    m_searchContainer->setStyleSheet(
        "background-color: rgba(255, 255, 255, 0.6);"
        "border-bottom: 1px solid rgba(0, 0, 0, 0.1);"
    );
    m_searchContainer->setFixedHeight(Style::HEADER_HEIGHT);
    
    QHBoxLayout *searchLayout = new QHBoxLayout(m_searchContainer);
    searchLayout->setContentsMargins(12, 0, 12, 0);
    searchLayout->setSpacing(10);
    
    // Select-all checkbox - FIXED: visible with checkmark
    m_selectAllCheckbox = new QCheckBox(m_searchContainer);
    m_selectAllCheckbox->setFixedSize(Style::CHECKBOX_SIZE, Style::CHECKBOX_SIZE);
    m_selectAllCheckbox->setStyleSheet(
        "QCheckBox {"
        "    spacing: 0px;"
        "}"
        "QCheckBox::indicator {"
        "    width: 16px;"
        "    height: 16px;"
        "    border: 2px solid rgba(0, 0, 0, 0.3);"
        "    border-radius: 3px;"
        "    background: white;"
        "}"
        "QCheckBox::indicator:hover {"
        "    border-color: #667eea;"
        "}"
        "QCheckBox::indicator:checked {"
        "    background: #667eea;"
        "    border-color: #667eea;"
        "    image: url(:/icons/check.svg);"
        "}"
    );
    m_selectAllCheckbox->setToolTip("Select all files");
    connect(m_selectAllCheckbox, &QCheckBox::toggled, this, &FileListWidget::onSelectAllToggled);
    searchLayout->addWidget(m_selectAllCheckbox);
    
    // Search input - FIXED: proper size and centered
    m_searchEdit = new QLineEdit(m_searchContainer);
    m_searchEdit->setPlaceholderText("Search by name or tag...");
    m_searchEdit->setFixedHeight(32);  // FIXED height
    m_searchEdit->setStyleSheet(
        "QLineEdit {"
        "    padding-left: 32px;"  // Space for icon
        "    padding-right: 8px;"
        "    border: 1px solid rgba(0, 0, 0, 0.15);"
        "    border-radius: 6px;"
        "    background: white url(:/icons/search.svg) 8px center no-repeat;"
        "    background-size: 16px 16px;"
        "    font-size: 13px;"
        "}"
        "QLineEdit:focus {"
        "    border-color: #667eea;"
        "    outline: none;"
        "}"
    );
    connect(m_searchEdit, &QLineEdit::textChanged, this, &FileListWidget::onSearchChanged);
    searchLayout->addWidget(m_searchEdit, 1);
    
    m_layout->addWidget(m_searchContainer);
    
    // Scrollable file list
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    m_scrollArea->setStyleSheet("background-color: transparent;");
    
    m_scrollContent = new QWidget();
    m_scrollLayout = new QVBoxLayout(m_scrollContent);
    m_scrollLayout->setContentsMargins(8, 8, 8, 8);
    m_scrollLayout->setSpacing(6);
    m_scrollLayout->addStretch();
    
    m_scrollArea->setWidget(m_scrollContent);
    m_layout->addWidget(m_scrollArea);
}

QVector<qint64> FileListWidget::getAllSubcategoryIds(qint64 categoryId, const QVector<Category> &categories)
{
    QVector<qint64> ids = {categoryId};
    
    for (const Category &cat : categories) {
        if (cat.parent_id.has_value() && cat.parent_id.value() == categoryId) {
            ids.append(getAllSubcategoryIds(cat.id, categories));
        }
    }
    
    return ids;
}

void FileListWidget::loadFiles(const QVector<Mod> &mods, const QVector<Category> &categories, qint64 categoryId)
{
    m_allFiles = mods;
    m_allCategories = categories;
    m_currentCategoryId = categoryId;
    updateFileList();
}

void FileListWidget::updateFileList()
{
    for (FileItem *item : m_fileItems) {
        item->deleteLater();
    }
    m_fileItems.clear();
    
    QLayoutItem *item;
    while ((item = m_scrollLayout->takeAt(0)) != nullptr) {
        if (item->widget()) {
            delete item->widget();
        }
        delete item;
    }
    
    QVector<qint64> categoryIds = getAllSubcategoryIds(m_currentCategoryId, m_allCategories);
    
    for (const Mod &mod : m_allFiles) {
        if (!categoryIds.contains(mod.category_id)) {
            continue;
        }
        
        if (!m_searchQuery.isEmpty()) {
            bool matchesSearch = mod.name.contains(m_searchQuery, Qt::CaseInsensitive);
            if (!matchesSearch && !mod.tags.isEmpty()) {
                for (const QString &tag : mod.tags) {
                    if (tag.contains(m_searchQuery, Qt::CaseInsensitive)) {
                        matchesSearch = true;
                        break;
                    }
                }
            }
            if (!matchesSearch) continue;
        }
        
        FileItem *fileItem = new FileItem(mod, m_scrollContent);
        fileItem->setSelected(mod.id == m_currentFileId);
        connect(fileItem, &FileItem::clicked, this, &FileListWidget::onFileItemClicked);
        connect(fileItem, &FileItem::checkStateChanged, this, &FileListWidget::onFileItemChecked);
        
        m_scrollLayout->insertWidget(m_scrollLayout->count() - 1, fileItem);
        m_fileItems.append(fileItem);
    }
    
    m_scrollLayout->addStretch();
    updateSelectAllCheckbox();
}

void FileListWidget::onSearchChanged(const QString &text)
{
    m_searchQuery = text;
    updateFileList();
}

void FileListWidget::onFileItemClicked(qint64 fileId)
{
    m_currentFileId = fileId;
    
    for (FileItem *item : m_fileItems) {
        item->setSelected(item->getFileId() == fileId);
    }
    
    emit fileSelected(fileId);
}

void FileListWidget::onFileItemChecked(qint64 fileId, bool checked)
{
    if (!m_updatingCheckboxes) {
        updateSelectAllCheckbox();
    }
    emit fileChecked(fileId, checked);
}

void FileListWidget::onSelectAllToggled(bool checked)
{
    m_updatingCheckboxes = true;
    
    for (FileItem *item : m_fileItems) {
        item->setChecked(checked);
        emit fileChecked(item->getFileId(), checked);
    }
    
    m_updatingCheckboxes = false;
}

void FileListWidget::updateSelectAllCheckbox()
{
    if (m_fileItems.isEmpty()) {
        m_selectAllCheckbox->setChecked(false);
        m_selectAllCheckbox->setEnabled(false);
        return;
    }
    
    m_selectAllCheckbox->setEnabled(true);
    
    int checkedCount = 0;
    for (FileItem *item : m_fileItems) {
        if (item->isChecked()) {
            checkedCount++;
        }
    }
    
    m_selectAllCheckbox->blockSignals(true);
    m_selectAllCheckbox->setChecked(checkedCount == m_fileItems.size() && checkedCount > 0);
    m_selectAllCheckbox->blockSignals(false);
}

QVector<qint64> FileListWidget::getCheckedFileIds() const
{
    QVector<qint64> ids;
    for (FileItem *item : m_fileItems) {
        if (item->isChecked()) {
            ids.append(item->getFileId());
        }
    }
    return ids;
}

void FileListWidget::clearSelection()
{
    m_currentFileId = -1;
    for (FileItem *item : m_fileItems) {
        item->setSelected(false);
    }
}

void FileListWidget::clearChecked()
{
    m_updatingCheckboxes = true;
    for (FileItem *item : m_fileItems) {
        item->setChecked(false);
    }
    m_updatingCheckboxes = false;
    updateSelectAllCheckbox();
}

void FileListWidget::selectAll()
{
    m_selectAllCheckbox->setChecked(true);
}

// ============================================================================
// FileDetailsPanel Implementation - FIXED overlapping and styling
// ============================================================================

FileDetailsPanel::FileDetailsPanel(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void FileDetailsPanel::setupUI()
{
    setStyleSheet(
        "FileDetailsPanel {"
        "    background-color: rgba(255, 255, 255, 0.5);"
        "    border-left: 1px solid rgba(0, 0, 0, 0.1);"
        "}"
    );
    setMinimumWidth(300);
    setMaximumWidth(600);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // Header - FIXED: match standard height
    QLabel *headerLabel = new QLabel("Preview", this);
    headerLabel->setStyleSheet(
        "font-size: 15px;"
        "font-weight: 600;"
        "color: #333333;"
        "padding: 0px 16px;"
        "border-bottom: 1px solid rgba(0, 0, 0, 0.1);"
        "background-color: rgba(255, 255, 255, 0.6);"
    );
    headerLabel->setFixedHeight(Style::HEADER_HEIGHT);
    headerLabel->setAlignment(Qt::AlignVCenter);
    mainLayout->addWidget(headerLabel);
    
    // Scrollable content
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    m_scrollArea->setStyleSheet("background-color: transparent;");
    
    m_scrollContent = new QWidget();
    QVBoxLayout *contentLayout = new QVBoxLayout(m_scrollContent);
    contentLayout->setContentsMargins(16, 16, 16, 16);
    contentLayout->setSpacing(16);
    
    // Name section
    m_nameContainer = new QWidget(m_scrollContent);
    QHBoxLayout *nameLayout = new QHBoxLayout(m_nameContainer);
    nameLayout->setContentsMargins(0, 0, 0, 0);
    nameLayout->setSpacing(8);
    
    m_nameLabel = new QLabel(m_scrollContent);
    m_nameLabel->setStyleSheet(
        "font-weight: 700;"
        "font-size: 16px;"
        "color: #333333;"
    );
    m_nameLabel->setWordWrap(true);
    nameLayout->addWidget(m_nameLabel, 1);
    
    m_editNameBtn = new QPushButton(m_scrollContent);
    m_editNameBtn->setFixedSize(28, 28);
    m_editNameBtn->setIcon(QIcon(":/icons/edit.svg"));
    m_editNameBtn->setIconSize(QSize(16, 16));
    m_editNameBtn->setStyleSheet(
        "QPushButton {"
        "    background: none;"
        "    border: none;"
        "    border-radius: 4px;"
        "}"
        "QPushButton:hover {"
        "    background-color: rgba(103, 126, 234, 0.1);"
        "}"
    );
    m_editNameBtn->setCursor(Qt::PointingHandCursor);
    connect(m_editNameBtn, &QPushButton::clicked, this, &FileDetailsPanel::onEditNameClicked);
    nameLayout->addWidget(m_editNameBtn);
    
    m_nameEdit = new QLineEdit(m_scrollContent);
    m_nameEdit->setStyleSheet(
        "QLineEdit {"
        "    padding: 6px 10px;"
        "    border: 2px solid #667eea;"
        "    border-radius: 4px;"
        "    font-size: 16px;"
        "    font-weight: 700;"
        "    background: white;"
        "}"
    );
    m_nameEdit->hide();
    connect(m_nameEdit, &QLineEdit::editingFinished, this, &FileDetailsPanel::onNameEditFinished);
    nameLayout->addWidget(m_nameEdit, 1);
    
    contentLayout->addWidget(m_nameContainer);
    
    // Preview section - FIXED: hint label positioning
    QWidget *previewWidget = new QWidget(m_scrollContent);
    QVBoxLayout *previewLayout = new QVBoxLayout(previewWidget);
    previewLayout->setContentsMargins(0, 0, 0, 0);
    previewLayout->setSpacing(8);
    
    m_previewLabel = new QLabel(m_scrollContent);
    m_previewLabel->setFixedHeight(Style::PREVIEW_HEIGHT);
    m_previewLabel->setAlignment(Qt::AlignCenter);
    m_previewLabel->setStyleSheet(
        "QLabel {"
        "    border: 2px dashed rgba(0, 0, 0, 0.2);"
        "    border-radius: 8px;"
        "    background-color: rgba(0, 0, 0, 0.02);"
        "}"
        "QLabel:hover {"
        "    border-color: #667eea;"
        "    background-color: rgba(103, 126, 234, 0.05);"
        "}"
    );
    
    // Icon instead of text inside
    QIcon imageIcon(":/icons/image.svg");
    m_previewLabel->setPixmap(imageIcon.pixmap(64, 64));
    m_previewLabel->setCursor(Qt::PointingHandCursor);
    m_previewLabel->installEventFilter(this);
    previewLayout->addWidget(m_previewLabel);
    
    // FIXED: hint label below, not overlapped
    m_previewHintLabel = new QLabel("Drag image here or click to upload", m_scrollContent);
    m_previewHintLabel->setAlignment(Qt::AlignCenter);
    m_previewHintLabel->setStyleSheet(
        "color: #888888;"
        "font-size: 11px;"
        "background: transparent;"
    );
    previewLayout->addWidget(m_previewHintLabel);
    
    contentLayout->addWidget(previewWidget);
    
    // Tags section
    QVBoxLayout *tagsLayout = new QVBoxLayout();
    tagsLayout->setSpacing(8);
    
    QLabel *tagsLabel = new QLabel("Tags", m_scrollContent);
    tagsLabel->setStyleSheet("font-weight: 600; color: #333333;");
    tagsLayout->addWidget(tagsLabel);
    
    m_tagInput = new QLineEdit(m_scrollContent);
    m_tagInput->setPlaceholderText("Add tag...");
    m_tagInput->setFixedHeight(32);
    m_tagInput->setStyleSheet(
        "QLineEdit {"
        "    padding: 6px 10px;"
        "    border: 1px solid rgba(0, 0, 0, 0.15);"
        "    border-radius: 4px;"
        "    background: white;"
        "    font-size: 13px;"
        "}"
        "QLineEdit:focus {"
        "    border-color: #667eea;"
        "}"
    );
    connect(m_tagInput, &QLineEdit::returnPressed, this, &FileDetailsPanel::onAddTagClicked);
    tagsLayout->addWidget(m_tagInput);
    
    m_tagChipsContainer = new QWidget(m_scrollContent);
    m_tagChipsContainer->setStyleSheet("background: transparent;");
    m_tagChipsLayout = new QVBoxLayout(m_tagChipsContainer);
    m_tagChipsLayout->setContentsMargins(0, 0, 0, 0);
    m_tagChipsLayout->setSpacing(6);
    tagsLayout->addWidget(m_tagChipsContainer);
    
    contentLayout->addLayout(tagsLayout);
    
    // Notes section - FIXED: round corners
    QVBoxLayout *notesLayout = new QVBoxLayout();
    notesLayout->setSpacing(8);
    
    QLabel *notesLabel = new QLabel("Notes", m_scrollContent);
    notesLabel->setStyleSheet("font-weight: 600; color: #333333;");
    notesLayout->addWidget(notesLabel);
    
    m_notesEdit = new QTextEdit(m_scrollContent);
    m_notesEdit->setPlaceholderText("Add notes about this mod...");
    m_notesEdit->setMinimumHeight(Style::NOTES_MIN_HEIGHT);
    m_notesEdit->setStyleSheet(
        "QTextEdit {"
        "    border: 1px solid rgba(0, 0, 0, 0.15);"
        "    border-radius: 6px;"  // FIXED: round corners
        "    padding: 10px;"
        "    font-size: 13px;"
        "    background: white;"
        "}"
        "QTextEdit:focus {"
        "    border-color: #667eea;"
        "}"
    );
    connect(m_notesEdit, &QTextEdit::textChanged, this, [this]() {
        emit notesChanged(m_notesEdit->toPlainText());
    });
    notesLayout->addWidget(m_notesEdit);
    
    contentLayout->addLayout(notesLayout);
    contentLayout->addStretch();
    
    m_scrollArea->setWidget(m_scrollContent);
    mainLayout->addWidget(m_scrollArea);
    
    // Empty state
    m_emptyLabel = new QLabel("No mod selected.", this);
    m_emptyLabel->setAlignment(Qt::AlignCenter);
    m_emptyLabel->setStyleSheet(
        "font-size: 13px;"
        "color: #888888;"
        "padding: 40px 20px;"
    );
    mainLayout->addWidget(m_emptyLabel);
    
    clear();
}

bool FileDetailsPanel::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == m_previewLabel && event->type() == QEvent::MouseButtonPress) {
        onPreviewClicked();
        return true;
    }
    return QWidget::eventFilter(obj, event);
}

void FileDetailsPanel::showFileDetails(const Mod &file, const QVector<QString> &allTags)
{
    m_currentMod = file;
    m_allTags = allTags;
    m_currentTags = file.tags;
    
    m_emptyLabel->hide();
    m_scrollArea->show();
    
    m_nameLabel->setText(file.name);
    m_nameLabel->show();
    m_editNameBtn->show();
    m_nameEdit->hide();
    
    // Preview image
    if (file.preview.has_value() && !file.preview.value().isEmpty()) {
        QPixmap pixmap;
        pixmap.loadFromData(QByteArray::fromBase64(file.preview.value().toLatin1()));
        m_previewLabel->setPixmap(pixmap.scaled(m_previewLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        m_previewLabel->setStyleSheet(
            "border: 2px solid rgba(0, 0, 0, 0.1);"
            "border-radius: 8px;"
            "background-color: white;"
        );
    } else {
        QIcon imageIcon(":/icons/image.svg");
        m_previewLabel->setPixmap(imageIcon.pixmap(64, 64));
        m_previewLabel->setStyleSheet(
            "QLabel {"
            "    border: 2px dashed rgba(0, 0, 0, 0.2);"
            "    border-radius: 8px;"
            "    background-color: rgba(0, 0, 0, 0.02);"
            "}"
            "QLabel:hover {"
            "    border-color: #667eea;"
            "    background-color: rgba(103, 126, 234, 0.05);"
            "}"
        );
    }
    
    updateTagsDisplay();
    
    m_notesEdit->blockSignals(true);
    m_notesEdit->setPlainText(file.notes);
    m_notesEdit->blockSignals(false);
    
    // FIXED: autocomplete with visible styling
    QCompleter *completer = new QCompleter(m_allTags, this);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setCompletionMode(QCompleter::PopupCompletion);
    completer->popup()->setStyleSheet(
        "QListView {"
        "    background-color: white;"  // FIXED: white background
        "    color: #333333;"
        "    border: 1px solid #667eea;"
        "    border-radius: 4px;"
        "    padding: 4px;"
        "}"
        "QListView::item {"
        "    padding: 6px 10px;"
        "    border-radius: 3px;"
        "}"
        "QListView::item:hover {"
        "    background-color: rgba(103, 126, 234, 0.1);"
        "}"
        "QListView::item:selected {"
        "    background-color: rgba(103, 126, 234, 0.2);"
        "    color: #667eea;"
        "}"
    );
    m_tagInput->setCompleter(completer);
}

void FileDetailsPanel::clear()
{
    m_scrollArea->hide();
    m_emptyLabel->show();
}

void FileDetailsPanel::onEditNameClicked()
{
    m_nameLabel->hide();
    m_editNameBtn->hide();
    m_nameEdit->setText(m_currentMod.name);
    m_nameEdit->show();
    m_nameEdit->setFocus();
    m_nameEdit->selectAll();
}

void FileDetailsPanel::onNameEditFinished()
{
    QString newName = m_nameEdit->text().trimmed();
    if (!newName.isEmpty() && newName != m_currentMod.name) {
        emit nameChanged(newName);
        m_currentMod.name = newName;
        m_nameLabel->setText(newName);
    }
    
    m_nameEdit->hide();
    m_nameLabel->show();
    m_editNameBtn->show();
}

void FileDetailsPanel::onPreviewClicked()
{
    emit previewUploadRequested();
}

void FileDetailsPanel::onAddTagClicked()
{
    QString tag = m_tagInput->text().trimmed();
    if (tag.isEmpty() || m_currentTags.contains(tag)) {
        m_tagInput->clear();
        return;
    }
    
    m_currentTags.append(tag);
    m_tagInput->clear();
    
    updateTagsDisplay();
    emit tagsChanged(m_currentTags);
}

void FileDetailsPanel::updateTagsDisplay()
{
    QLayoutItem *item;
    while ((item = m_tagChipsLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    
    if (m_currentTags.isEmpty()) {
        QLabel *emptyLabel = new QLabel("No tags", m_tagChipsContainer);
        emptyLabel->setStyleSheet("color: #888888; font-size: 12px;");
        m_tagChipsLayout->addWidget(emptyLabel);
        return;
    }
    
    // FIXED: pure colors with visible remove button
    QStringList tagColors = {"#667eea", "#27ae60", "#e74c3c", "#f39c12", "#9b59b6"};
    
    QWidget *chipsWidget = new QWidget(m_tagChipsContainer);
    chipsWidget->setStyleSheet("background: transparent;");
    QHBoxLayout *chipsLayout = new QHBoxLayout(chipsWidget);
    chipsLayout->setContentsMargins(0, 0, 0, 0);
    chipsLayout->setSpacing(6);
    
    for (int i = 0; i < m_currentTags.size(); ++i) {
        QString tag = m_currentTags[i];
        QString color = tagColors[i % tagColors.size()];
        
        QWidget *chip = new QWidget(chipsWidget);
        QHBoxLayout *chipLayout = new QHBoxLayout(chip);
        chipLayout->setContentsMargins(10, 4, 10, 4);
        chipLayout->setSpacing(6);
        
        QLabel *tagLabel = new QLabel(tag, chip);
        tagLabel->setStyleSheet(
            "color: white;"
            "font-size: 12px;"
            "font-weight: 500;"
            "background: transparent;"
        );
        chipLayout->addWidget(tagLabel);
        
        // FIXED: visible remove button
        QPushButton *removeBtn = new QPushButton("×", chip);
        removeBtn->setFixedSize(16, 16);
        removeBtn->setStyleSheet(
            "QPushButton {"
            "    background: rgba(0, 0, 0, 0.2);"  // FIXED: darker background
            "    border: none;"
            "    color: white;"
            "    font-size: 14px;"
            "    font-weight: bold;"
            "    border-radius: 8px;"
            "}"
            "QPushButton:hover {"
            "    background: rgba(0, 0, 0, 0.4);"
            "}"
        );
        removeBtn->setCursor(Qt::PointingHandCursor);
        connect(removeBtn, &QPushButton::clicked, this, [this, tag]() {
            m_currentTags.removeAll(tag);
            updateTagsDisplay();
            emit tagsChanged(m_currentTags);
        });
        chipLayout->addWidget(removeBtn);
        
        // FIXED: round corners on tags
        chip->setStyleSheet(
            "background-color: " + color + ";"
            "border-radius: 12px;"  // FIXED: round corners
        );
        
        chipsLayout->addWidget(chip);
    }
    
    chipsLayout->addStretch();
    m_tagChipsLayout->addWidget(chipsWidget);
}

// ============================================================================
// ManagerView Implementation - FIXED all layout issues
// ============================================================================

ManagerView::ManagerView(DatabaseManager *dbManager, QWidget *parent)
    : QWidget(parent)
    , m_dbManager(dbManager)
    , m_currentProjectId(-1)
    , m_currentCategoryId(1)
    , m_currentFileId(-1)
    , m_previewVisible(false)
{
    setupUI();
}

void ManagerView::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    m_splitter = new QSplitter(Qt::Horizontal, this);
    m_splitter->setHandleWidth(4);
    m_splitter->setStyleSheet(
        "QSplitter::handle {"
        "    background: rgba(0, 0, 0, 0.1);"
        "}"
        "QSplitter::handle:hover {"
        "    background: rgba(103, 126, 234, 0.5);"
        "}"
    );
    
    // ========== LEFT PANEL: Categories ==========
    m_leftPanel = new QWidget();
    m_leftPanel->setStyleSheet("background-color: rgba(255, 255, 255, 0.5);");
    m_leftPanel->setMinimumWidth(240);
    m_leftPanel->setMaximumWidth(500);
    
    QVBoxLayout *leftLayout = new QVBoxLayout(m_leftPanel);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(0);
    
    // Header - FIXED: standard height
    QLabel *categoryHeaderLabel = new QLabel("Categories", m_leftPanel);
    categoryHeaderLabel->setStyleSheet(
        "font-weight: 600;"
        "font-size: 15px;"
        "color: #333333;"
        "padding: 0px 16px;"
        "border-bottom: 1px solid rgba(0, 0, 0, 0.1);"
        "background-color: rgba(255, 255, 255, 0.6);"
    );
    categoryHeaderLabel->setFixedHeight(Style::HEADER_HEIGHT);
    categoryHeaderLabel->setAlignment(Qt::AlignVCenter);
    leftLayout->addWidget(categoryHeaderLabel);
    
    // Category tree
    m_categoryTree = new CategoryTreeWidget(m_leftPanel);
    connect(m_categoryTree, &CategoryTreeWidget::categorySelected, this, &ManagerView::onCategorySelected);
    leftLayout->addWidget(m_categoryTree);
    
    // Footer - FIXED: standard height with properly sized buttons
    QWidget *categoryFooter = new QWidget(m_leftPanel);
    categoryFooter->setStyleSheet(
        "background-color: rgba(255, 255, 255, 0.6);"
        "border-top: 1px solid rgba(0, 0, 0, 0.1);"
    );
    categoryFooter->setFixedHeight(Style::FOOTER_HEIGHT);
    
    QHBoxLayout *categoryFooterLayout = new QHBoxLayout(categoryFooter);
    categoryFooterLayout->setContentsMargins(12, 0, 12, 0);
    categoryFooterLayout->setSpacing(8);
    
    QString buttonStyle = getButtonStyle();
    
    m_addCategoryBtn = new QPushButton(categoryFooter);
    m_addCategoryBtn->setIcon(QIcon(":/icons/add.svg"));
    m_addCategoryBtn->setIconSize(QSize(Style::ICON_SIZE, Style::ICON_SIZE));
    m_addCategoryBtn->setText("Add");
    m_addCategoryBtn->setFixedHeight(32);  // FIXED: fit in footer
    m_addCategoryBtn->setStyleSheet(buttonStyle);
    m_addCategoryBtn->setCursor(Qt::PointingHandCursor);
    connect(m_addCategoryBtn, &QPushButton::clicked, this, &ManagerView::onAddCategory);
    categoryFooterLayout->addWidget(m_addCategoryBtn);
    
    m_deleteCategoryBtn = new QPushButton(categoryFooter);
    m_deleteCategoryBtn->setIcon(QIcon(":/icons/delete.svg"));
    m_deleteCategoryBtn->setIconSize(QSize(Style::ICON_SIZE, Style::ICON_SIZE));
    m_deleteCategoryBtn->setText("Delete");
    m_deleteCategoryBtn->setFixedHeight(32);
    m_deleteCategoryBtn->setStyleSheet(buttonStyle);
    m_deleteCategoryBtn->setCursor(Qt::PointingHandCursor);
    connect(m_deleteCategoryBtn, &QPushButton::clicked, this, &ManagerView::onDeleteCategory);
    categoryFooterLayout->addWidget(m_deleteCategoryBtn);
    
    categoryFooterLayout->addStretch();
    
    leftLayout->addWidget(categoryFooter);
    
    m_splitter->addWidget(m_leftPanel);
    
    // ========== MIDDLE PANEL: Files ==========
    m_middlePanel = new QWidget();
    m_middlePanel->setStyleSheet("background-color: rgba(255, 255, 255, 0.3);");
    m_middlePanel->setMinimumWidth(300);
    
    QVBoxLayout *middleLayout = new QVBoxLayout(m_middlePanel);
    middleLayout->setContentsMargins(0, 0, 0, 0);
    middleLayout->setSpacing(0);
    
    // Header - FIXED: standard height with Move To button centered
    QWidget *filesHeaderWidget = new QWidget(m_middlePanel);
    filesHeaderWidget->setStyleSheet(
        "background-color: rgba(255, 255, 255, 0.6);"
        "border-bottom: 1px solid rgba(0, 0, 0, 0.1);"
    );
    filesHeaderWidget->setFixedHeight(Style::HEADER_HEIGHT);
    
    QHBoxLayout *filesHeaderLayout = new QHBoxLayout(filesHeaderWidget);
    filesHeaderLayout->setContentsMargins(16, 0, 16, 0);
    filesHeaderLayout->setSpacing(12);
    
    QLabel *filesHeaderLabel = new QLabel("Files", m_middlePanel);
    filesHeaderLabel->setStyleSheet(
        "font-weight: 600;"
        "font-size: 15px;"
        "color: #333333;"
    );
    filesHeaderLayout->addWidget(filesHeaderLabel);
    
    filesHeaderLayout->addStretch();
    
    // FIXED: Move To button sized properly
    m_moveToBtn = new QPushButton(m_middlePanel);
    m_moveToBtn->setIcon(QIcon(":/icons/move.svg"));
    m_moveToBtn->setIconSize(QSize(Style::ICON_SIZE, Style::ICON_SIZE));
    m_moveToBtn->setText("Move To");
    m_moveToBtn->setFixedHeight(32);  // FIXED: centered in header
    m_moveToBtn->setStyleSheet(buttonStyle);
    m_moveToBtn->setCursor(Qt::PointingHandCursor);
    m_moveToBtn->setEnabled(false);
    connect(m_moveToBtn, &QPushButton::clicked, this, &ManagerView::onMoveTo);
    filesHeaderLayout->addWidget(m_moveToBtn);
    
    middleLayout->addWidget(filesHeaderWidget);
    
    // File list
    m_fileList = new FileListWidget(m_middlePanel);
    connect(m_fileList, &FileListWidget::fileSelected, this, &ManagerView::onFileSelected);
    connect(m_fileList, &FileListWidget::fileChecked, this, &ManagerView::onFileChecked);
    middleLayout->addWidget(m_fileList);
    
    // Footer - FIXED: standard height, buttons on left
    QWidget *fileFooter = new QWidget(m_middlePanel);
    fileFooter->setStyleSheet(
        "background-color: rgba(255, 255, 255, 0.6);"
        "border-top: 1px solid rgba(0, 0, 0, 0.1);"
    );
    fileFooter->setFixedHeight(Style::FOOTER_HEIGHT);
    
    QHBoxLayout *fileFooterLayout = new QHBoxLayout(fileFooter);
    fileFooterLayout->setContentsMargins(12, 0, 12, 0);
    fileFooterLayout->setSpacing(8);
    
    // Bulk info label
    m_bulkInfoLabel = new QLabel(m_middlePanel);
    m_bulkInfoLabel->setStyleSheet(
        "padding: 6px 12px;"
        "background-color: rgba(103, 126, 234, 0.1);"
        "color: #667eea;"
        "border-radius: 4px;"
        "font-size: 12px;"
        "font-weight: 500;"
    );
    m_bulkInfoLabel->hide();
    fileFooterLayout->addWidget(m_bulkInfoLabel);
    
    // Single-select buttons (LEFT side)
    m_addFileBtn = new QPushButton(fileFooter);
    m_addFileBtn->setIcon(QIcon(":/icons/add.svg"));
    m_addFileBtn->setIconSize(QSize(Style::ICON_SIZE, Style::ICON_SIZE));
    m_addFileBtn->setText("Add");
    m_addFileBtn->setFixedHeight(32);
    m_addFileBtn->setStyleSheet(buttonStyle);
    m_addFileBtn->setCursor(Qt::PointingHandCursor);
    connect(m_addFileBtn, &QPushButton::clicked, this, &ManagerView::onAddFile);
    fileFooterLayout->addWidget(m_addFileBtn);
    
    m_toggleFileBtn = new QPushButton(fileFooter);
    m_toggleFileBtn->setIcon(QIcon(":/icons/toggle.svg"));
    m_toggleFileBtn->setIconSize(QSize(Style::ICON_SIZE, Style::ICON_SIZE));
    m_toggleFileBtn->setText("Enable");
    m_toggleFileBtn->setFixedHeight(32);
    m_toggleFileBtn->setStyleSheet(buttonStyle);
    m_toggleFileBtn->setCursor(Qt::PointingHandCursor);
    m_toggleFileBtn->setEnabled(false);
    connect(m_toggleFileBtn, &QPushButton::clicked, this, &ManagerView::onToggleFile);
    fileFooterLayout->addWidget(m_toggleFileBtn);
    
    m_deleteFileBtn = new QPushButton(fileFooter);
    m_deleteFileBtn->setIcon(QIcon(":/icons/delete.svg"));
    m_deleteFileBtn->setIconSize(QSize(Style::ICON_SIZE, Style::ICON_SIZE));
    m_deleteFileBtn->setText("Delete");
    m_deleteFileBtn->setFixedHeight(32);
    m_deleteFileBtn->setStyleSheet(buttonStyle);
    m_deleteFileBtn->setCursor(Qt::PointingHandCursor);
    m_deleteFileBtn->setEnabled(false);
    connect(m_deleteFileBtn, &QPushButton::clicked, this, &ManagerView::onDeleteFile);
    fileFooterLayout->addWidget(m_deleteFileBtn);
    
    // Multi-select buttons
    m_bulkEnableBtn = new QPushButton(fileFooter);
    m_bulkEnableBtn->setIcon(QIcon(":/icons/toggle.svg"));
    m_bulkEnableBtn->setIconSize(QSize(Style::ICON_SIZE, Style::ICON_SIZE));
    m_bulkEnableBtn->setText("Enable Selected");
    m_bulkEnableBtn->setFixedHeight(32);
    m_bulkEnableBtn->setStyleSheet(buttonStyle);
    m_bulkEnableBtn->setCursor(Qt::PointingHandCursor);
    m_bulkEnableBtn->hide();
    connect(m_bulkEnableBtn, &QPushButton::clicked, this, &ManagerView::onBulkEnable);
    fileFooterLayout->addWidget(m_bulkEnableBtn);
    
    m_bulkDisableBtn = new QPushButton(fileFooter);
    m_bulkDisableBtn->setIcon(QIcon(":/icons/toggle.svg"));
    m_bulkDisableBtn->setIconSize(QSize(Style::ICON_SIZE, Style::ICON_SIZE));
    m_bulkDisableBtn->setText("Disable Selected");
    m_bulkDisableBtn->setFixedHeight(32);
    m_bulkDisableBtn->setStyleSheet(buttonStyle);
    m_bulkDisableBtn->setCursor(Qt::PointingHandCursor);
    m_bulkDisableBtn->hide();
    connect(m_bulkDisableBtn, &QPushButton::clicked, this, &ManagerView::onBulkDisable);
    fileFooterLayout->addWidget(m_bulkDisableBtn);
    
    m_bulkDeleteBtn = new QPushButton(fileFooter);
    m_bulkDeleteBtn->setIcon(QIcon(":/icons/delete.svg"));
    m_bulkDeleteBtn->setIconSize(QSize(Style::ICON_SIZE, Style::ICON_SIZE));
    m_bulkDeleteBtn->setText("Delete Selected");
    m_bulkDeleteBtn->setFixedHeight(32);
    m_bulkDeleteBtn->setStyleSheet(buttonStyle);
    m_bulkDeleteBtn->setCursor(Qt::PointingHandCursor);
    m_bulkDeleteBtn->hide();
    connect(m_bulkDeleteBtn, &QPushButton::clicked, this, &ManagerView::onBulkDelete);
    fileFooterLayout->addWidget(m_bulkDeleteBtn);
    
    fileFooterLayout->addStretch();
    
    middleLayout->addWidget(fileFooter);
    
    m_splitter->addWidget(m_middlePanel);
    
    // ========== RIGHT PANEL: Preview ==========
    m_rightPanel = new QWidget();
    m_detailsPanel = new FileDetailsPanel(m_rightPanel);
    connect(m_detailsPanel, &FileDetailsPanel::notesChanged, this, &ManagerView::onNotesChanged);
    connect(m_detailsPanel, &FileDetailsPanel::nameChanged, this, &ManagerView::onNameChanged);
    connect(m_detailsPanel, &FileDetailsPanel::tagsChanged, this, &ManagerView::onTagsChanged);
    connect(m_detailsPanel, &FileDetailsPanel::previewUploadRequested, this, &ManagerView::onPreviewUploadRequested);
    
    QVBoxLayout *rightLayout = new QVBoxLayout(m_rightPanel);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->addWidget(m_detailsPanel);
    
    m_rightPanel->hide();  // Start hidden
    m_splitter->addWidget(m_rightPanel);
    
    // Set stretch factors
    m_splitter->setStretchFactor(0, 0);  // FIXED: left panel doesn't resize
    m_splitter->setStretchFactor(1, 1);  // Middle takes available space
    m_splitter->setStretchFactor(2, 0);  // Right panel fixed width
    
    mainLayout->addWidget(m_splitter);
}

QString ManagerView::getButtonStyle() const
{
    return 
        "QPushButton {"
        "    padding: 6px 12px;"
        "    background-color: rgba(255, 255, 255, 0.8);"
        "    color: #4a4a4a;"
        "    border: 1px solid rgba(0, 0, 0, 0.15);"
        "    border-radius: 4px;"
        "    font-size: 13px;"
        "    font-weight: 500;"
        "}"
        "QPushButton:hover:enabled {"
        "    background-color: white;"
        "    border-color: #667eea;"
        "    color: #667eea;"
        "}"
        "QPushButton:pressed:enabled {"
        "    background-color: rgba(103, 126, 234, 0.1);"
        "}"
        "QPushButton:disabled {"
        "    opacity: 0.5;"
        "}";
}

void ManagerView::loadProject(qint64 projectId)
{
    m_currentProjectId = projectId;
    loadData();
}

void ManagerView::loadData()
{
    if (m_currentProjectId < 0) {
        return;
    }
    
    if (!m_dbManager->loadGameDatabase(m_currentProjectId)) {
        QMessageBox::critical(this, "Error", "Failed to load project data.");
        return;
    }
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) {
        return;
    }
    
    m_categoryTree->loadCategories(db->categories);
    m_categoryTree->selectCategory(m_currentCategoryId);
    
    m_fileList->loadFiles(db->mods, db->categories, m_currentCategoryId);
}

void ManagerView::saveData()
{
    m_dbManager->saveCurrentDatabase();
}

void ManagerView::refreshView()
{
    loadData();
}

void ManagerView::onCategorySelected(qint64 categoryId)
{
    m_currentCategoryId = categoryId;
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (db) {
        m_fileList->loadFiles(db->mods, db->categories, m_currentCategoryId);
    }
}

void ManagerView::onFileSelected(qint64 fileId)
{
    // FIXED: Toggle preview on repeated clicks
    if (m_currentFileId == fileId && m_previewVisible) {
        togglePreviewPanel();
        return;
    }
    
    m_currentFileId = fileId;
    updateButtonStates();
    
    if (fileId >= 0) {
        Database *db = m_dbManager->getCurrentDatabase();
        if (db) {
            for (const Mod &mod : db->mods) {
                if (mod.id == fileId) {
                    QVector<QString> allTags;
                    for (const Mod &m : db->mods) {
                        for (const QString &tag : m.tags) {
                            if (!allTags.contains(tag)) {
                                allTags.append(tag);
                            }
                        }
                    }
                    m_detailsPanel->showFileDetails(mod, allTags);
                    if (!m_previewVisible) {
                        togglePreviewPanel();
                    }
                    break;
                }
            }
        }
    } else {
        m_detailsPanel->clear();
        if (m_previewVisible) {
            togglePreviewPanel();
        }
    }
    
    emit fileSelected(fileId);
}

void ManagerView::onFileChecked(qint64 fileId, bool checked)
{
    if (checked) {
        if (!m_checkedFileIds.contains(fileId)) {
            m_checkedFileIds.append(fileId);
        }
    } else {
        m_checkedFileIds.removeAll(fileId);
    }
    
    updateButtonStates();
}

void ManagerView::togglePreviewPanel()
{
    m_previewVisible = !m_previewVisible;
    m_rightPanel->setVisible(m_previewVisible);
}

void ManagerView::updateButtonStates()
{
    bool hasChecked = !m_checkedFileIds.isEmpty();
    bool hasSelected = m_currentFileId >= 0;
    
    // Bulk info
    m_bulkInfoLabel->setVisible(hasChecked);
    if (hasChecked) {
        m_bulkInfoLabel->setText(QString("%1 selected").arg(m_checkedFileIds.size()));
    }
    
    // Button visibility
    m_addFileBtn->setVisible(!hasChecked);
    m_toggleFileBtn->setVisible(!hasChecked);
    m_deleteFileBtn->setVisible(!hasChecked);
    
    m_bulkEnableBtn->setVisible(hasChecked);
    m_bulkDisableBtn->setVisible(hasChecked);
    m_bulkDeleteBtn->setVisible(hasChecked);
    
    // Button states
    m_toggleFileBtn->setEnabled(hasSelected);
    m_deleteFileBtn->setEnabled(hasSelected);
    m_moveToBtn->setEnabled(hasSelected || hasChecked);
    
    // Update toggle text
    if (hasSelected) {
        Database *db = m_dbManager->getCurrentDatabase();
        if (db) {
            for (const Mod &mod : db->mods) {
                if (mod.id == m_currentFileId) {
                    m_toggleFileBtn->setText(mod.enabled ? "Disable" : "Enable");
                    break;
                }
            }
        }
    }
    
    // FIXED: Hide preview only on multi-select, not single select
    if (hasChecked && m_previewVisible) {
        m_rightPanel->hide();
        m_previewVisible = false;
    }
}

// Database operations remain the same
void ManagerView::onAddCategory()
{
    bool ok;
    QString name = QInputDialog::getText(this, "Add Category", 
        "Category name:", QLineEdit::Normal, "", &ok);
    
    if (ok && !name.isEmpty()) {
        Database *db = m_dbManager->getCurrentDatabase();
        if (!db) return;
        
        qint64 maxId = 0;
        for (const Category &cat : db->categories) {
            if (cat.id > maxId) maxId = cat.id;
        }
        
        Category newCat;
        newCat.id = maxId + 1;
        newCat.name = name;
        newCat.parent_id = m_currentCategoryId;
        newCat.expanded = true;
        
        db->categories.append(newCat);
        saveData();
        loadData();
    }
}

void ManagerView::onDeleteCategory()
{
    if (m_currentCategoryId == 1) {
        QMessageBox::warning(this, "Cannot Delete", "Cannot delete root category.");
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Delete Category",
        "Delete this category? Files will be moved to parent category.",
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        Database *db = m_dbManager->getCurrentDatabase();
        if (!db) return;
        
        qint64 parentId = 1;
        for (const Category &cat : db->categories) {
            if (cat.id == m_currentCategoryId && cat.parent_id.has_value()) {
                parentId = cat.parent_id.value();
                break;
            }
        }
        
        for (Mod &mod : db->mods) {
            if (mod.category_id == m_currentCategoryId) {
                mod.category_id = parentId;
            }
        }
        
        db->categories.removeIf([this](const Category &cat) {
            return cat.id == m_currentCategoryId;
        });
        
        m_currentCategoryId = parentId;
        saveData();
        loadData();
    }
}

void ManagerView::onAddFile()
{
    bool ok;
    QString name = QInputDialog::getText(this, "Add File", 
        "File name:", QLineEdit::Normal, "", &ok);
    
    if (ok && !name.isEmpty()) {
        Database *db = m_dbManager->getCurrentDatabase();
        if (!db) return;
        
        qint64 maxId = 0;
        for (const Mod &mod : db->mods) {
            if (mod.id > maxId) maxId = mod.id;
        }
        
        Mod newMod;
        newMod.id = maxId + 1;
        newMod.name = name;
        newMod.category_id = m_currentCategoryId;
        newMod.enabled = true;
        newMod.notes = "";
        
        db->mods.append(newMod);
        saveData();
        
        m_fileList->loadFiles(db->mods, db->categories, m_currentCategoryId);
    }
}

void ManagerView::onDeleteFile()
{
    if (m_currentFileId < 0) return;
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Delete File",
        "Delete this file?",
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        Database *db = m_dbManager->getCurrentDatabase();
        if (!db) return;
        
        db->mods.removeIf([this](const Mod &mod) {
            return mod.id == m_currentFileId;
        });
        
        m_currentFileId = -1;
        saveData();
        
        m_fileList->loadFiles(db->mods, db->categories, m_currentCategoryId);
        updateButtonStates();
        m_detailsPanel->clear();
    }
}

void ManagerView::onToggleFile()
{
    if (m_currentFileId < 0) return;
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (Mod &mod : db->mods) {
        if (mod.id == m_currentFileId) {
            mod.enabled = !mod.enabled;
            break;
        }
    }
    
    saveData();
    m_fileList->loadFiles(db->mods, db->categories, m_currentCategoryId);
    updateButtonStates();
}

void ManagerView::onBulkEnable()
{
    if (m_checkedFileIds.isEmpty()) return;
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (Mod &mod : db->mods) {
        if (m_checkedFileIds.contains(mod.id)) {
            mod.enabled = true;
        }
    }
    
    saveData();
    m_checkedFileIds.clear();
    m_fileList->clearChecked();
    m_fileList->loadFiles(db->mods, db->categories, m_currentCategoryId);
    updateButtonStates();
}

void ManagerView::onBulkDisable()
{
    if (m_checkedFileIds.isEmpty()) return;
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (Mod &mod : db->mods) {
        if (m_checkedFileIds.contains(mod.id)) {
            mod.enabled = false;
        }
    }
    
    saveData();
    m_checkedFileIds.clear();
    m_fileList->clearChecked();
    m_fileList->loadFiles(db->mods, db->categories, m_currentCategoryId);
    updateButtonStates();
}

void ManagerView::onBulkDelete()
{
    if (m_checkedFileIds.isEmpty()) return;
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Delete Multiple Files",
        QString("Delete %1 files?").arg(m_checkedFileIds.size()),
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        Database *db = m_dbManager->getCurrentDatabase();
        if (!db) return;
        
        db->mods.removeIf([this](const Mod &mod) {
            return m_checkedFileIds.contains(mod.id);
        });
        
        m_checkedFileIds.clear();
        saveData();
        
        m_fileList->loadFiles(db->mods, db->categories, m_currentCategoryId);
        updateButtonStates();
    }
}

void ManagerView::onMoveTo()
{
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    QDialog dialog(this);
    dialog.setWindowTitle("Move To Category");
    dialog.setMinimumSize(500, 400);
    
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    
    QLabel *label = new QLabel("Select target category:", &dialog);
    layout->addWidget(label);
    
    CategoryTreeWidget *tree = new CategoryTreeWidget(&dialog);
    tree->loadCategories(db->categories);
    layout->addWidget(tree);
    
    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    layout->addWidget(buttons);
    
    if (dialog.exec() == QDialog::Accepted) {
        qint64 targetCategoryId = tree->getSelectedCategoryId();
        
        if (!m_checkedFileIds.isEmpty()) {
            for (Mod &mod : db->mods) {
                if (m_checkedFileIds.contains(mod.id)) {
                    mod.category_id = targetCategoryId;
                }
            }
            m_checkedFileIds.clear();
            m_fileList->clearChecked();
        } else if (m_currentFileId >= 0) {
            for (Mod &mod : db->mods) {
                if (mod.id == m_currentFileId) {
                    mod.category_id = targetCategoryId;
                    break;
                }
            }
        }
        
        saveData();
        m_fileList->loadFiles(db->mods, db->categories, m_currentCategoryId);
        updateButtonStates();
    }
}

void ManagerView::onNotesChanged(const QString &notes)
{
    if (m_currentFileId < 0) return;
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (Mod &mod : db->mods) {
        if (mod.id == m_currentFileId) {
            mod.notes = notes;
            saveData();
            break;
        }
    }
}

void ManagerView::onNameChanged(const QString &newName)
{
    if (m_currentFileId < 0) return;
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (Mod &mod : db->mods) {
        if (mod.name == newName && mod.id != m_currentFileId) {
            QMessageBox::warning(this, "Error", "A file with this name already exists!");
            return;
        }
    }
    
    for (Mod &mod : db->mods) {
        if (mod.id == m_currentFileId) {
            mod.name = newName;
            saveData();
            m_fileList->loadFiles(db->mods, db->categories, m_currentCategoryId);
            break;
        }
    }
}

void ManagerView::onTagsChanged(const QVector<QString> &tags)
{
    if (m_currentFileId < 0) return;
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (Mod &mod : db->mods) {
        if (mod.id == m_currentFileId) {
            mod.tags = tags;
            
            for (const QString &tag : tags) {
                if (!db->tags.contains(tag)) {
                    db->tags.append(tag);
                }
            }
            
            saveData();
            m_fileList->loadFiles(db->mods, db->categories, m_currentCategoryId);
            break;
        }
    }
}

void ManagerView::onPreviewUploadRequested()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Select Preview Image", 
        QString(), "Images (*.png *.jpg *.jpeg *.bmp)");
    
    if (fileName.isEmpty() || m_currentFileId < 0) return;
    
    QPixmap pixmap(fileName);
    if (pixmap.isNull()) return;
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    QByteArray byteArray;
    QBuffer buffer(&byteArray);
    buffer.open(QIODevice::WriteOnly);
    pixmap.save(&buffer, "PNG");
    QString previewData = QString(byteArray.toBase64());
    
    for (Mod &mod : db->mods) {
        if (mod.id == m_currentFileId) {
            mod.preview = previewData;
            saveData();
            
            QVector<QString> allTags;
            for (const Mod &m : db->mods) {
                for (const QString &tag : m.tags) {
                    if (!allTags.contains(tag)) {
                        allTags.append(tag);
                    }
                }
            }
            m_detailsPanel->showFileDetails(mod, allTags);
            break;
        }
    }
}
