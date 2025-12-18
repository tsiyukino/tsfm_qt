#include "managerview.h"
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>

// CategoryTreeWidget implementation
CategoryTreeWidget::CategoryTreeWidget(QWidget *parent)
    : QTreeWidget(parent)
{
    setHeaderLabel("Categories");
    setSelectionMode(QAbstractItemView::SingleSelection);
    setIndentation(20);
    setAnimated(true);
    setStyleSheet(
        "QTreeWidget {"
        "    background-color: #ffffff;"
        "    border: none;"
        "    outline: none;"
        "}"
        "QTreeWidget::item {"
        "    padding: 8px;"
        "    border-radius: 4px;"
        "    color: #333333;"
        "}"
        "QTreeWidget::item:hover {"
        "    background-color: #f5f5f5;"
        "}"
        "QTreeWidget::item:selected {"
        "    background-color: #e3f2fd;"
        "    color: #1976d2;"
        "}"
    );
    
    connect(this, &QTreeWidget::itemClicked, this, &CategoryTreeWidget::onItemClicked);
}

void CategoryTreeWidget::loadCategories(const QVector<Category> &categories)
{
    clear();
    
    // Find root category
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
            
            item->setText(0, cat.name);
            item->setData(0, Qt::UserRole, cat.id);
            
            // Find children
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
        // Search from root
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

// FileListWidget implementation
FileListWidget::FileListWidget(QWidget *parent)
    : QWidget(parent)
    , m_currentCategoryId(-1)
{
    setupUI();
}

void FileListWidget::setupUI()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(8);
    
    // Search bar
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Search files...");
    m_searchEdit->setStyleSheet(
        "QLineEdit {"
        "    padding: 8px 12px;"
        "    border: 1px solid #e0e0e0;"
        "    border-radius: 6px;"
        "    background-color: #ffffff;"
        "}"
        "QLineEdit:focus {"
        "    border-color: #1976d2;"
        "}"
    );
    connect(m_searchEdit, &QLineEdit::textChanged, this, &FileListWidget::onSearchChanged);
    m_layout->addWidget(m_searchEdit);
    
    // File list
    m_listWidget = new QListWidget(this);
    m_listWidget->setStyleSheet(
        "QListWidget {"
        "    background-color: #ffffff;"
        "    border: 1px solid #e0e0e0;"
        "    border-radius: 6px;"
        "    outline: none;"
        "}"
        "QListWidget::item {"
        "    padding: 10px;"
        "    border-bottom: 1px solid #f5f5f5;"
        "    color: #333333;"
        "}"
        "QListWidget::item:hover {"
        "    background-color: #f5f5f5;"
        "}"
        "QListWidget::item:selected {"
        "    background-color: #e3f2fd;"
        "    color: #1976d2;"
        "}"
    );
    connect(m_listWidget, &QListWidget::itemClicked, this, &FileListWidget::onItemClicked);
    connect(m_listWidget, &QListWidget::itemDoubleClicked, this, &FileListWidget::onItemDoubleClicked);
    m_layout->addWidget(m_listWidget);
}

void FileListWidget::loadFiles(const QVector<Mod> &mods, qint64 categoryId)
{
    m_allFiles = mods;
    m_currentCategoryId = categoryId;
    updateFileList();
}

void FileListWidget::updateFileList()
{
    m_listWidget->clear();
    
    for (const Mod &mod : m_allFiles) {
        if (mod.category_id != m_currentCategoryId) {
            continue;
        }
        
        // Apply search filter
        if (!m_searchQuery.isEmpty()) {
            if (!mod.name.contains(m_searchQuery, Qt::CaseInsensitive)) {
                continue;
            }
        }
        
        QListWidgetItem *item = new QListWidgetItem(m_listWidget);
        
        QString displayText = mod.name;
        if (mod.enabled) {
            displayText += "  [Enabled]";
        } else {
            displayText += "  [Disabled]";
        }
        
        item->setText(displayText);
        item->setData(Qt::UserRole, mod.id);
        
        // Color based on enabled state
        if (mod.enabled) {
            item->setForeground(QBrush(QColor("#27ae60")));
        } else {
            item->setForeground(QBrush(QColor("#999999")));
        }
    }
}

QVector<qint64> FileListWidget::getSelectedFileIds() const
{
    QVector<qint64> ids;
    QList<QListWidgetItem*> items = m_listWidget->selectedItems();
    for (QListWidgetItem *item : items) {
        ids.append(item->data(Qt::UserRole).toLongLong());
    }
    return ids;
}

qint64 FileListWidget::getSelectedFileId() const
{
    QListWidgetItem *item = m_listWidget->currentItem();
    if (item) {
        return item->data(Qt::UserRole).toLongLong();
    }
    return -1;
}

void FileListWidget::clearSelection()
{
    m_listWidget->clearSelection();
}

void FileListWidget::onItemClicked(QListWidgetItem *item)
{
    if (item) {
        emit fileSelected(item->data(Qt::UserRole).toLongLong());
    }
}

void FileListWidget::onItemDoubleClicked(QListWidgetItem *item)
{
    if (item) {
        emit fileDoubleClicked(item->data(Qt::UserRole).toLongLong());
    }
}

void FileListWidget::onSearchChanged(const QString &text)
{
    m_searchQuery = text;
    updateFileList();
}

// ManagerView implementation
ManagerView::ManagerView(DatabaseManager *dbManager, QWidget *parent)
    : QWidget(parent)
    , m_dbManager(dbManager)
    , m_currentProjectId(-1)
    , m_currentCategoryId(1)
    , m_currentFileId(-1)
{
    setupUI();
}

void ManagerView::setupUI()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    m_splitter = new QSplitter(Qt::Horizontal, this);
    
    // Left panel - Categories
    m_leftPanel = new QWidget();
    m_leftPanel->setStyleSheet("background-color: #fafafa; border-right: 1px solid #e0e0e0;");
    QVBoxLayout *leftLayout = new QVBoxLayout(m_leftPanel);
    leftLayout->setContentsMargins(12, 12, 12, 12);
    leftLayout->setSpacing(12);
    
    QLabel *categoryLabel = new QLabel("Categories", m_leftPanel);
    categoryLabel->setStyleSheet("font-weight: 600; font-size: 14px; color: #333333;");
    leftLayout->addWidget(categoryLabel);
    
    m_categoryTree = new CategoryTreeWidget(m_leftPanel);
    connect(m_categoryTree, &CategoryTreeWidget::categorySelected, this, &ManagerView::onCategorySelected);
    leftLayout->addWidget(m_categoryTree);
    
    QHBoxLayout *categoryButtonLayout = new QHBoxLayout();
    m_addCategoryBtn = new QPushButton("Add", m_leftPanel);
    m_addCategoryBtn->setStyleSheet(
        "QPushButton {"
        "    padding: 6px 12px;"
        "    background-color: #4CAF50;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #5568d3;"
        "}"
    );
    connect(m_addCategoryBtn, &QPushButton::clicked, this, &ManagerView::onAddCategory);
    categoryButtonLayout->addWidget(m_addCategoryBtn);
    
    m_deleteCategoryBtn = new QPushButton("Delete", m_leftPanel);
    m_deleteCategoryBtn->setStyleSheet(
        "QPushButton {"
        "    padding: 6px 12px;"
        "    background-color: #e74c3c;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #c0392b;"
        "}"
    );
    connect(m_deleteCategoryBtn, &QPushButton::clicked, this, &ManagerView::onDeleteCategory);
    categoryButtonLayout->addWidget(m_deleteCategoryBtn);
    
    leftLayout->addLayout(categoryButtonLayout);
    
    m_leftPanel->setMinimumWidth(200);
    m_leftPanel->setMaximumWidth(400);
    m_splitter->addWidget(m_leftPanel);
    
    // Middle panel - Files
    m_middlePanel = new QWidget();
    m_middlePanel->setStyleSheet("background-color: #ffffff;");
    QVBoxLayout *middleLayout = new QVBoxLayout(m_middlePanel);
    middleLayout->setContentsMargins(12, 12, 12, 12);
    middleLayout->setSpacing(12);
    
    QLabel *filesLabel = new QLabel("Files", m_middlePanel);
    filesLabel->setStyleSheet("font-weight: 600; font-size: 14px; color: #333333;");
    middleLayout->addWidget(filesLabel);
    
    m_fileList = new FileListWidget(m_middlePanel);
    connect(m_fileList, &FileListWidget::fileSelected, this, &ManagerView::onFileSelected);
    middleLayout->addWidget(m_fileList);
    
    QHBoxLayout *fileButtonLayout = new QHBoxLayout();
    
    m_addFileBtn = new QPushButton("Add File", m_middlePanel);
    m_addFileBtn->setStyleSheet(
        "QPushButton {"
        "    padding: 6px 12px;"
        "    background-color: #4CAF50;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #5568d3;"
        "}"
    );
    connect(m_addFileBtn, &QPushButton::clicked, this, &ManagerView::onAddFile);
    fileButtonLayout->addWidget(m_addFileBtn);
    
    m_toggleFileBtn = new QPushButton("Toggle", m_middlePanel);
    m_toggleFileBtn->setEnabled(false);
    m_toggleFileBtn->setStyleSheet(
        "QPushButton {"
        "    padding: 6px 12px;"
        "    background-color: #f39c12;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "}"
        "QPushButton:hover:enabled {"
        "    background-color: #e67e22;"
        "}"
        "QPushButton:disabled {"
        "    background-color: #cccccc;"
        "}"
    );
    connect(m_toggleFileBtn, &QPushButton::clicked, this, &ManagerView::onToggleFile);
    fileButtonLayout->addWidget(m_toggleFileBtn);
    
    m_deleteFileBtn = new QPushButton("Delete", m_middlePanel);
    m_deleteFileBtn->setEnabled(false);
    m_deleteFileBtn->setStyleSheet(
        "QPushButton {"
        "    padding: 6px 12px;"
        "    background-color: #e74c3c;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 4px;"
        "}"
        "QPushButton:hover:enabled {"
        "    background-color: #c0392b;"
        "}"
        "QPushButton:disabled {"
        "    background-color: #cccccc;"
        "}"
    );
    connect(m_deleteFileBtn, &QPushButton::clicked, this, &ManagerView::onDeleteFile);
    fileButtonLayout->addWidget(m_deleteFileBtn);
    
    middleLayout->addLayout(fileButtonLayout);
    
    m_splitter->addWidget(m_middlePanel);
    
    // Right panel - File Details
    m_rightPanel = new QWidget(this);
    m_detailsPanel = new FileDetailsPanel(m_rightPanel);
    connect(m_detailsPanel, &FileDetailsPanel::notesChanged, this, &ManagerView::onNotesChanged);
    QVBoxLayout *rightLayout = new QVBoxLayout(m_rightPanel);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->addWidget(m_detailsPanel);
    
    m_splitter->addWidget(m_rightPanel);
    
    m_splitter->setStretchFactor(0, 1);
    m_splitter->setStretchFactor(1, 2);
    m_splitter->setStretchFactor(2, 1);
    
    mainLayout->addWidget(m_splitter);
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
    
    // Load categories
    m_categoryTree->loadCategories(db->categories);
    m_categoryTree->selectCategory(m_currentCategoryId);
    
    // Load files for current category
    m_fileList->loadFiles(db->mods, m_currentCategoryId);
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
        m_fileList->loadFiles(db->mods, m_currentCategoryId);
    }
}

void ManagerView::onFileSelected(qint64 fileId)
{
    m_currentFileId = fileId;
    m_toggleFileBtn->setEnabled(fileId >= 0);
    m_deleteFileBtn->setEnabled(fileId >= 0);
    
    if (fileId >= 0) {
        Database *db = m_dbManager->getCurrentDatabase();
        if (db) {
            for (const Mod &mod : db->mods) {
                if (mod.id == fileId) {
                    // Find category name
                    QString categoryName = "";
                    for (const Category &cat : db->categories) {
                        if (cat.id == mod.category_id) {
                            categoryName = cat.name;
                            break;
                        }
                    }
                    m_detailsPanel->showFileDetails(mod, categoryName);
                    break;
                }
            }
        }
    } else {
        m_detailsPanel->clear();
    }
    
    emit fileSelected(fileId);
}

void ManagerView::onAddCategory()
{
    bool ok;
    QString name = QInputDialog::getText(this, "Add Category", 
        "Category name:", QLineEdit::Normal, "", &ok);
    
    if (ok && !name.isEmpty()) {
        Database *db = m_dbManager->getCurrentDatabase();
        if (!db) return;
        
        // Find max ID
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
        
        // Find parent
        qint64 parentId = 1;
        for (const Category &cat : db->categories) {
            if (cat.id == m_currentCategoryId && cat.parent_id.has_value()) {
                parentId = cat.parent_id.value();
                break;
            }
        }
        
        // Move files to parent
        for (Mod &mod : db->mods) {
            if (mod.category_id == m_currentCategoryId) {
                mod.category_id = parentId;
            }
        }
        
        // Remove category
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
        
        // Find max ID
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
        
        m_fileList->loadFiles(db->mods, m_currentCategoryId);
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
        
        m_fileList->loadFiles(db->mods, m_currentCategoryId);
        m_toggleFileBtn->setEnabled(false);
        m_deleteFileBtn->setEnabled(false);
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
    m_fileList->loadFiles(db->mods, m_currentCategoryId);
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

// FileDetailsPanel implementation
FileDetailsPanel::FileDetailsPanel(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void FileDetailsPanel::setupUI()
{
    setStyleSheet("background-color: #ffffff; border-left: 1px solid #e0e0e0;");
    setMinimumWidth(300);
    setMaximumWidth(500);
    
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(20, 20, 20, 20);
    m_layout->setSpacing(16);
    
    // Header
    QLabel *headerLabel = new QLabel("File Details", this);
    headerLabel->setStyleSheet(
        "font-size: 18px;"
        "font-weight: 600;"
        "color: #333333;"
        "padding-bottom: 12px;"
        "border-bottom: 1px solid #e0e0e0;"
    );
    m_layout->addWidget(headerLabel);
    
    // File name
    m_nameLabel = new QLabel(this);
    m_nameLabel->setStyleSheet(
        "font-size: 16px;"
        "font-weight: 600;"
        "color: #333333;"
        "padding: 8px 0px;"
    );
    m_nameLabel->setWordWrap(true);
    m_layout->addWidget(m_nameLabel);
    
    // Status
    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet(
        "font-size: 14px;"
        "padding: 6px 12px;"
        "border-radius: 4px;"
    );
    m_layout->addWidget(m_statusLabel);
    
    // Category
    QLabel *catTitleLabel = new QLabel("Category:", this);
    catTitleLabel->setStyleSheet("font-size: 13px; color: #666666; margin-top: 8px;");
    m_layout->addWidget(catTitleLabel);
    
    m_categoryLabel = new QLabel(this);
    m_categoryLabel->setStyleSheet("font-size: 14px; color: #333333;");
    m_layout->addWidget(m_categoryLabel);
    
    // Notes
    QLabel *notesTitleLabel = new QLabel("Notes:", this);
    notesTitleLabel->setStyleSheet("font-size: 13px; color: #666666; margin-top: 16px;");
    m_layout->addWidget(notesTitleLabel);
    
    m_notesEdit = new QTextEdit(this);
    m_notesEdit->setStyleSheet(
        "QTextEdit {"
        "    border: 1px solid #e0e0e0;"
        "    border-radius: 6px;"
        "    padding: 8px;"
        "    font-size: 13px;"
        "    background-color: #ffffff;"
        "}"
    );
    m_notesEdit->setPlaceholderText("Add notes about this file...");
    connect(m_notesEdit, &QTextEdit::textChanged, this, [this]() {
        emit notesChanged(m_notesEdit->toPlainText());
    });
    m_layout->addWidget(m_notesEdit, 1);
    
    // Empty state
    m_emptyLabel = new QLabel("No file selected", this);
    m_emptyLabel->setStyleSheet(
        "font-size: 14px;"
        "color: #999999;"
        "padding: 40px;"
    );
    m_emptyLabel->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(m_emptyLabel);
    
    clear();
}

void FileDetailsPanel::showFileDetails(const Mod &file, const QString &categoryName)
{
    m_emptyLabel->hide();
    m_nameLabel->show();
    m_statusLabel->show();
    m_categoryLabel->show();
    m_notesEdit->show();
    
    m_nameLabel->setText(file.name);
    
    if (file.enabled) {
        m_statusLabel->setText("Enabled");
        m_statusLabel->setStyleSheet(
            "font-size: 14px;"
            "padding: 6px 12px;"
            "border-radius: 4px;"
            "background-color: #4CAF50;"
            "color: white;"
        );
    } else {
        m_statusLabel->setText("Disabled");
        m_statusLabel->setStyleSheet(
            "font-size: 14px;"
            "padding: 6px 12px;"
            "border-radius: 4px;"
            "background-color: #999999;"
            "color: white;"
        );
    }
    
    m_categoryLabel->setText(categoryName.isEmpty() ? "Unknown" : categoryName);
    
    m_notesEdit->blockSignals(true);
    m_notesEdit->setPlainText(file.notes);
    m_notesEdit->blockSignals(false);
}

void FileDetailsPanel::clear()
{
    m_nameLabel->hide();
    m_statusLabel->hide();
    m_categoryLabel->hide();
    m_notesEdit->hide();
    m_emptyLabel->show();
}

