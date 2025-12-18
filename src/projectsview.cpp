#include "projectsview.h"
#include "projecttype.h"
#include "projectdialog.h"
#include <QMessageBox>
#include <QMouseEvent>

// ProjectCard implementation
ProjectCard::ProjectCard(const Project &project, QWidget *parent)
    : QFrame(parent)
    , m_project(project)
    , m_isHovered(false)
{
    setupUI();
}

void ProjectCard::setupUI()
{
    setFixedSize(220, 300);
    setCursor(Qt::PointingHandCursor);
    setFrameShape(QFrame::Box);
    
    setStyleSheet(
        "ProjectCard {"
        "    background-color: white;"
        "    border-radius: 16px;"
        "    border: 2px solid rgba(0, 0, 0, 0.1);"
        "}"
        "ProjectCard:hover {"
        "    border-color: #333333;"
        "    background-color: rgba(103, 126, 234, 0.05);"
        "}"
    );
    
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(12);
    
    // Get project type
    ProjectType projectType = ProjectTypeRegistry::instance().getType(m_project.projectTypeId);
    
    // Preview or icon
    QLabel *previewLabel = new QLabel(this);
    previewLabel->setFixedHeight(150);
    previewLabel->setAlignment(Qt::AlignCenter);
    
    if (m_project.preview.has_value()) {
        QPixmap pixmap;
        pixmap.loadFromData(QByteArray::fromBase64(m_project.preview.value().toLatin1()));
        previewLabel->setPixmap(pixmap.scaled(200, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        // Show colored box based on project type
        QString bgColor = "#667eea";
        if (projectType.id == "mod") bgColor = "#27ae60";
        else if (projectType.id == "plugin") bgColor = "#f39c12";
        
        previewLabel->setStyleSheet(QString(
            "background-color: %1;"
            "border-radius: 8px;"
        ).arg(bgColor));
    }
    
    layout->addWidget(previewLabel);
    
    // Project name
    QLabel *nameLabel = new QLabel(m_project.name, this);
    nameLabel->setStyleSheet(
        "font-size: 16px;"
        "font-weight: 600;"
        "color: #333333;"
    );
    nameLabel->setWordWrap(true);
    nameLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(nameLabel);
    
    // Project type badge
    QString badgeBgColor = "#e3f2fd";
    QString badgeTextColor = "#1976d2";
    if (projectType.id == "mod") {
        badgeBgColor = "#e8f5e9";
        badgeTextColor = "#2e7d32";
    } else if (projectType.id == "plugin") {
        badgeBgColor = "#fff3e0";
        badgeTextColor = "#ef6c00";
    }
    
    QLabel *typeLabel = new QLabel(projectType.name, this);
    typeLabel->setStyleSheet(QString(
        "font-size: 11px;"
        "color: %2;"
        "background-color: %1;"
        "border-radius: 10px;"
        "padding: 4px 12px;"
    ).arg(badgeBgColor, badgeTextColor));
    typeLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(typeLabel);
    
    layout->addStretch();
}

void ProjectCard::enterEvent(QEnterEvent *event)
{
    m_isHovered = true;
    update();
    QFrame::enterEvent(event);
}

void ProjectCard::leaveEvent(QEvent *event)
{
    m_isHovered = false;
    update();
    QFrame::leaveEvent(event);
}

void ProjectCard::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        if (event->modifiers() & Qt::ControlModifier) {
            emit editProject(m_project.id);
        } else {
            emit openProject(m_project.id);
        }
    }
    QFrame::mousePressEvent(event);
}

// ProjectsView implementation
ProjectsView::ProjectsView(DatabaseManager *dbManager, QWidget *parent)
    : QWidget(parent)
    , m_dbManager(dbManager)
{
    setupUI();
    loadProjects();
}

void ProjectsView::setupUI()
{
    setStyleSheet("background-color: #f5f5f5;");
    
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(40, 40, 40, 40);
    m_mainLayout->setSpacing(20);
    
    // Header with title and add button
    QHBoxLayout *headerLayout = new QHBoxLayout();
    
    m_headerLabel = new QLabel("Choose a Project", this);
    m_headerLabel->setStyleSheet(
        "font-size: 48px;"
        "font-weight: 700;"
        "color: #333333;"
    );
    headerLayout->addWidget(m_headerLabel);
    
    headerLayout->addStretch();
    
    m_addButton = new QPushButton("+ Add Project", this);
    m_addButton->setMinimumSize(140, 40);
    m_addButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #4CAF50;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 8px;"
        "    padding: 12px 24px;"
        "    font-size: 14px;"
        "    font-weight: 600;"
        "}"
        "QPushButton:hover {"
        "    background-color: #45a049;"
        "}"
    );
    m_addButton->setCursor(Qt::PointingHandCursor);
    connect(m_addButton, &QPushButton::clicked, this, &ProjectsView::onAddProject);
    headerLayout->addWidget(m_addButton);
    
    m_mainLayout->addLayout(headerLayout);
    
    // Scroll area for projects
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setFrameShape(QFrame::NoFrame);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    
    m_scrollContent = new QWidget();
    m_gridLayout = new QGridLayout(m_scrollContent);
    m_gridLayout->setSpacing(24);
    m_gridLayout->setContentsMargins(0, 0, 0, 0);
    
    m_scrollArea->setWidget(m_scrollContent);
    m_mainLayout->addWidget(m_scrollArea);
}

void ProjectsView::loadProjects()
{
    clearProjectCards();
    
    if (!m_dbManager->loadGames()) {
        return;
    }
    
    QVector<Project> projects = m_dbManager->getGames();
    
    if (projects.isEmpty()) {
        // Show empty state
        QLabel *emptyLabel = new QLabel("No projects yet. Click '+ Add Project' to get started!", m_scrollContent);
        emptyLabel->setStyleSheet(
            "font-size: 18px;"
            "color: #666666;"
            "padding: 60px;"
        );
        emptyLabel->setAlignment(Qt::AlignCenter);
        m_gridLayout->addWidget(emptyLabel, 0, 0, 1, 4);
        return;
    }
    
    // Add project cards in grid
    int row = 0;
    int col = 0;
    int maxCols = 4;
    
    for (const Project &project : projects) {
        ProjectCard *card = new ProjectCard(project, m_scrollContent);
        connect(card, &ProjectCard::openProject, this, &ProjectsView::onOpenProject);
        connect(card, &ProjectCard::editProject, this, &ProjectsView::onEditProject);
        
        m_gridLayout->addWidget(card, row, col);
        m_projectCards.append(card);
        
        col++;
        if (col >= maxCols) {
            col = 0;
            row++;
        }
    }
    
    // Add stretch to push cards to top
    m_gridLayout->setRowStretch(row + 1, 1);
}

void ProjectsView::clearProjectCards()
{
    for (ProjectCard *card : m_projectCards) {
        card->deleteLater();
    }
    m_projectCards.clear();
    
    // Clear layout
    QLayoutItem *item;
    while ((item = m_gridLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
}

void ProjectsView::refreshProjects()
{
    loadProjects();
}

void ProjectsView::onAddProject()
{
    ProjectDialog dialog(this);
    
    if (dialog.exec() == QDialog::Accepted) {
        Project newProject = dialog.getProject();
        
        // Add project to database
        if (m_dbManager->addGame(newProject)) {
            refreshProjects();
        } else {
            QMessageBox::critical(this, "Error", "Failed to create project.");
        }
    }
}

void ProjectsView::onOpenProject(qint64 projectId)
{
    emit projectSelected(projectId);
}

void ProjectsView::onEditProject(qint64 projectId)
{
    // Find the project
    QVector<Project> projects = m_dbManager->getGames();
    Project *foundProject = nullptr;
    
    for (Project &project : projects) {
        if (project.id == projectId) {
            foundProject = &project;
            break;
        }
    }
    
    if (!foundProject) {
        QMessageBox::critical(this, "Error", "Project not found.");
        return;
    }
    
    ProjectDialog dialog(this, foundProject);
    
    if (dialog.exec() == QDialog::Accepted) {
        Project updatedProject = dialog.getProject();
        
        // Update project in database
        if (m_dbManager->updateGame(updatedProject)) {
            refreshProjects();
        } else {
            QMessageBox::critical(this, "Error", "Failed to update project.");
        }
    }
}
