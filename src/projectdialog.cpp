#include "projectdialog.h"
#include <QMouseEvent>
#include <QMessageBox>
#include <QPixmap>
#include <QDateTime>
#include <QBuffer>

// ProjectTypeCard implementation
ProjectTypeCard::ProjectTypeCard(const ProjectType &type, QWidget *parent)
    : QFrame(parent)
    , m_type(type)
    , m_selected(false)
    , m_hovered(false)
{
    setupUI();
}

void ProjectTypeCard::setupUI()
{
    setFixedSize(180, 160);
    setCursor(Qt::PointingHandCursor);
    
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(8);
    
    // Type indicator (simple colored box for now)
    QLabel *iconLabel = new QLabel(this);
    iconLabel->setFixedSize(48, 48);
    iconLabel->setAlignment(Qt::AlignCenter);
    
    // Different background color based on type
    QString bgColor = "#4CAF50";
    if (m_type.id == "mod") bgColor = "#27ae60";
    else if (m_type.id == "plugin") bgColor = "#f39c12";
    
    iconLabel->setStyleSheet(QString(
        "background-color: %1;"
        "border-radius: 24px;"
    ).arg(bgColor));
    
    QHBoxLayout *iconLayout = new QHBoxLayout();
    iconLayout->addStretch();
    iconLayout->addWidget(iconLabel);
    iconLayout->addStretch();
    layout->addLayout(iconLayout);
    
    // Name
    QLabel *nameLabel = new QLabel(m_type.name, this);
    nameLabel->setStyleSheet("font-size: 14px; font-weight: 600;");
    nameLabel->setAlignment(Qt::AlignCenter);
    nameLabel->setWordWrap(true);
    layout->addWidget(nameLabel);
    
    // Description
    QLabel *descLabel = new QLabel(m_type.description, this);
    descLabel->setStyleSheet("font-size: 11px; color: #666666;");
    descLabel->setAlignment(Qt::AlignCenter);
    descLabel->setWordWrap(true);
    layout->addWidget(descLabel);
    
    updateStyle();
}

void ProjectTypeCard::setSelected(bool selected)
{
    m_selected = selected;
    updateStyle();
}

void ProjectTypeCard::updateStyle()
{
    if (m_selected) {
        setStyleSheet(
            "ProjectTypeCard {"
            "    background-color: rgba(103, 126, 234, 0.1);"
            "    border: 2px solid #4CAF50;"
            "    border-radius: 12px;"
            "}"
        );
    } else if (m_hovered) {
        setStyleSheet(
            "ProjectTypeCard {"
            "    background-color: rgba(103, 126, 234, 0.05);"
            "    border: 2px solid rgba(103, 126, 234, 0.3);"
            "    border-radius: 12px;"
            "}"
        );
    } else {
        setStyleSheet(
            "ProjectTypeCard {"
            "    background-color: white;"
            "    border: 2px solid rgba(0, 0, 0, 0.1);"
            "    border-radius: 12px;"
            "}"
        );
    }
}

void ProjectTypeCard::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit clicked();
    }
    QFrame::mousePressEvent(event);
}

void ProjectTypeCard::enterEvent(QEnterEvent *event)
{
    m_hovered = true;
    updateStyle();
    QFrame::enterEvent(event);
}

void ProjectTypeCard::leaveEvent(QEvent *event)
{
    m_hovered = false;
    updateStyle();
    QFrame::leaveEvent(event);
}

// ProjectDialog implementation
ProjectDialog::ProjectDialog(QWidget *parent, Project *project)
    : QDialog(parent)
    , m_editMode(project != nullptr)
    , m_selectedProjectTypeId("file")
{
    if (m_editMode) {
        m_project = *project;
        m_selectedProjectTypeId = m_project.projectTypeId;
        if (m_project.preview.has_value()) {
            m_previewData = m_project.preview.value();
        }
    } else {
        m_project.id = QDateTime::currentMSecsSinceEpoch();
        m_project.projectTypeId = "file";
        m_project.root_folder = "";
    }
    
    setupUI();
}

void ProjectDialog::setupUI()
{
    setWindowTitle(m_editMode ? "Edit Project" : "New Project");
    setMinimumSize(700, 650);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(20);
    
    // Title
    QLabel *titleLabel = new QLabel(m_editMode ? "Edit Project" : "Create New Project", this);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: 600; color: #333333;");
    mainLayout->addWidget(titleLabel);
    
    // Project name
    QLabel *nameLabel = new QLabel("Project Name *", this);
    nameLabel->setStyleSheet("font-weight: 600;");
    mainLayout->addWidget(nameLabel);
    
    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText("Enter project name");
    m_nameEdit->setText(m_project.name);
    m_nameEdit->setStyleSheet(
        "QLineEdit {"
        "    padding: 10px;"
        "    border: 2px solid rgba(0, 0, 0, 0.1);"
        "    border-radius: 6px;"
        "    font-size: 14px;"
        "}"
        "QLineEdit:focus {"
        "    border-color: #333333;"
        "}"
    );
    mainLayout->addWidget(m_nameEdit);
    
    // Description
    QLabel *descLabel = new QLabel("Description", this);
    descLabel->setStyleSheet("font-weight: 600;");
    mainLayout->addWidget(descLabel);
    
    m_descriptionEdit = new QTextEdit(this);
    m_descriptionEdit->setPlaceholderText("Enter project description (optional)");
    m_descriptionEdit->setText(m_project.description);
    m_descriptionEdit->setMaximumHeight(80);
    m_descriptionEdit->setStyleSheet(
        "QTextEdit {"
        "    padding: 10px;"
        "    border: 2px solid rgba(0, 0, 0, 0.1);"
        "    border-radius: 6px;"
        "    font-size: 14px;"
        "}"
        "QTextEdit:focus {"
        "    border-color: #333333;"
        "}"
    );
    mainLayout->addWidget(m_descriptionEdit);
    
    // Root folder (only for new projects or can be changed)
    QLabel *folderLabel = new QLabel("Root Folder *", this);
    folderLabel->setStyleSheet("font-weight: 600;");
    mainLayout->addWidget(folderLabel);
    
    QHBoxLayout *folderLayout = new QHBoxLayout();
    m_rootFolderEdit = new QLineEdit(this);
    m_rootFolderEdit->setPlaceholderText("Select root folder");
    m_rootFolderEdit->setText(m_project.root_folder);
    m_rootFolderEdit->setReadOnly(true);
    m_rootFolderEdit->setStyleSheet(
        "QLineEdit {"
        "    padding: 10px;"
        "    border: 2px solid rgba(0, 0, 0, 0.1);"
        "    border-radius: 6px;"
        "    font-size: 14px;"
        "}"
    );
    folderLayout->addWidget(m_rootFolderEdit);
    
    m_browseButton = new QPushButton("Browse...", this);
    m_browseButton->setStyleSheet(
        "QPushButton {"
        "    padding: 10px 20px;"
        "    background-color: #333333;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 6px;"
        "    font-weight: 600;"
        "}"
        "QPushButton:hover {"
        "    background-color: #5568d3;"
        "}"
    );
    connect(m_browseButton, &QPushButton::clicked, this, &ProjectDialog::onBrowseRootFolder);
    folderLayout->addWidget(m_browseButton);
    
    mainLayout->addLayout(folderLayout);
    
    // Project type selection
    QLabel *typeLabel = new QLabel("Project Type *", this);
    typeLabel->setStyleSheet("font-weight: 600;");
    mainLayout->addWidget(typeLabel);
    
    m_projectTypeContainer = new QWidget(this);
    m_projectTypeLayout = new QHBoxLayout(m_projectTypeContainer);
    m_projectTypeLayout->setSpacing(12);
    mainLayout->addWidget(m_projectTypeContainer);
    
    loadProjectTypes();
    
    // Features info
    m_featuresLabel = new QLabel(this);
    m_featuresLabel->setStyleSheet(
        "background-color: rgba(103, 126, 234, 0.05);"
        "border-left: 3px solid #4CAF50;"
        "padding: 12px;"
        "border-radius: 4px;"
        "font-size: 13px;"
    );
    m_featuresLabel->setWordWrap(true);
    mainLayout->addWidget(m_featuresLabel);
    
    updateFeaturesList();
    
    // Preview upload (optional)
    QLabel *previewLabel = new QLabel("Preview Image (optional)", this);
    previewLabel->setStyleSheet("font-weight: 600;");
    mainLayout->addWidget(previewLabel);
    
    QHBoxLayout *previewLayout = new QHBoxLayout();
    
    m_previewLabel = new QLabel(this);
    m_previewLabel->setFixedSize(100, 100);
    m_previewLabel->setStyleSheet(
        "border: 2px dashed rgba(0, 0, 0, 0.2);"
        "border-radius: 6px;"
        "background-color: rgba(0, 0, 0, 0.02);"
    );
    m_previewLabel->setAlignment(Qt::AlignCenter);
    
    if (!m_previewData.isEmpty()) {
        QPixmap pixmap;
        pixmap.loadFromData(QByteArray::fromBase64(m_previewData.toLatin1()));
        m_previewLabel->setPixmap(pixmap.scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        m_previewLabel->setText("No image");
    }
    
    previewLayout->addWidget(m_previewLabel);
    
    m_uploadPreviewButton = new QPushButton("Upload Image", this);
    m_uploadPreviewButton->setStyleSheet(
        "QPushButton {"
        "    padding: 10px 20px;"
        "    border: 2px solid #4CAF50;"
        "    color: #333333;"
        "    background-color: white;"
        "    border-radius: 6px;"
        "    font-weight: 600;"
        "}"
        "QPushButton:hover {"
        "    background-color: rgba(103, 126, 234, 0.1);"
        "}"
    );
    connect(m_uploadPreviewButton, &QPushButton::clicked, this, &ProjectDialog::onUploadPreview);
    previewLayout->addWidget(m_uploadPreviewButton);
    previewLayout->addStretch();
    
    mainLayout->addLayout(previewLayout);
    
    mainLayout->addStretch();
    
    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    m_cancelButton = new QPushButton("Cancel", this);
    m_cancelButton->setStyleSheet(
        "QPushButton {"
        "    padding: 10px 24px;"
        "    background-color: rgba(0, 0, 0, 0.05);"
        "    color: #666;"
        "    border: none;"
        "    border-radius: 6px;"
        "    font-weight: 600;"
        "}"
        "QPushButton:hover {"
        "    background-color: rgba(0, 0, 0, 0.1);"
        "}"
    );
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    buttonLayout->addWidget(m_cancelButton);
    
    m_saveButton = new QPushButton(m_editMode ? "Save Changes" : "Create Project", this);
    m_saveButton->setStyleSheet(
        "QPushButton {"
        "    padding: 10px 24px;"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
        "        stop:0 #4CAF50, stop:1 #45a049);"
        "    color: white;"
        "    border: none;"
        "    border-radius: 6px;"
        "    font-weight: 600;"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
        "        stop:0 #5568d3, stop:1 #6a3f8f);"
        "}"
    );
    connect(m_saveButton, &QPushButton::clicked, this, &ProjectDialog::onSave);
    buttonLayout->addWidget(m_saveButton);
    
    mainLayout->addLayout(buttonLayout);
}

void ProjectDialog::loadProjectTypes()
{
    QVector<ProjectType> types = ProjectTypeRegistry::instance().getAllTypes();
    
    for (const ProjectType &type : types) {
        ProjectTypeCard *card = new ProjectTypeCard(type, m_projectTypeContainer);
        card->setSelected(type.id == m_selectedProjectTypeId);
        
        connect(card, &ProjectTypeCard::clicked, this, [this, card]() {
            // Deselect all
            for (ProjectTypeCard *c : m_typeCards) {
                c->setSelected(false);
            }
            // Select clicked
            card->setSelected(true);
            m_selectedProjectTypeId = card->getTypeId();
            updateFeaturesList();
        });
        
        m_projectTypeLayout->addWidget(card);
        m_typeCards.append(card);
    }
    
    m_projectTypeLayout->addStretch();
}

void ProjectDialog::updateFeaturesList()
{
    ProjectType type = ProjectTypeRegistry::instance().getType(m_selectedProjectTypeId);
    
    QStringList features;
    if (type.features & Feature_Categories) features << "Folder Organization";
    if (type.features & Feature_Tags) features << "Tags";
    if (type.features & Feature_Notes) features << "Notes";
    if (type.features & Feature_Preview) features << "Preview Images";
    if (type.features & Feature_EnableDisable) features << "Enable/Disable Toggle";
    if (type.features & Feature_Search) features << "Search";
    if (type.features & Feature_Bulk) features << "Bulk Operations";
    
    m_featuresLabel->setText("<b>Features:</b> " + features.join(" • "));
}

void ProjectDialog::onBrowseRootFolder()
{
    QString folder = QFileDialog::getExistingDirectory(this, "Select Root Folder");
    if (!folder.isEmpty()) {
        m_rootFolderEdit->setText(folder);
    }
}

void ProjectDialog::onUploadPreview()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Select Preview Image", 
        QString(), "Images (*.png *.jpg *.jpeg *.bmp)");
    
    if (!fileName.isEmpty()) {
        QPixmap pixmap(fileName);
        if (!pixmap.isNull()) {
            m_previewLabel->setPixmap(pixmap.scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            
            // Convert to base64
            QByteArray byteArray;
            QBuffer buffer(&byteArray);
            buffer.open(QIODevice::WriteOnly);
            pixmap.save(&buffer, "PNG");
            m_previewData = QString(byteArray.toBase64());
        }
    }
}

bool ProjectDialog::validateInput()
{
    if (m_nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please enter a project name.");
        return false;
    }
    
    if (m_rootFolderEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please select a root folder.");
        return false;
    }
    
    return true;
}

void ProjectDialog::onSave()
{
    if (!validateInput()) {
        return;
    }
    
    m_project.name = m_nameEdit->text().trimmed();
    m_project.description = m_descriptionEdit->toPlainText().trimmed();
    m_project.projectTypeId = m_selectedProjectTypeId;
    m_project.root_folder = m_rootFolderEdit->text().trimmed();
    
    if (!m_previewData.isEmpty()) {
        m_project.preview = m_previewData;
    } else {
        m_project.preview = std::nullopt;
    }
    
    accept();
}
