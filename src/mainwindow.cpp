#include "mainwindow.h"
#include "sidebarwidget.h"
#include "homeview.h"
#include "projectsview.h"
#include "managerview.h"
#include "views.h"
#include <QFile>
#include <QTextStream>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_currentProjectId(-1)
    , m_hasProjectSelected(false)
{
    setWindowTitle("File Manager");
    setMinimumSize(1200, 800);
    
    m_dbManager = new DatabaseManager();
    
    setupUI();
    applyStyles();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    // Central widget
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);
    
    m_mainLayout = new QHBoxLayout(m_centralWidget);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);
    
    // Sidebar
    m_sidebar = new SidebarWidget(m_centralWidget);
    m_mainLayout->addWidget(m_sidebar);
    
    // Stacked widget for views
    m_stackedWidget = new QStackedWidget(m_centralWidget);
    m_mainLayout->addWidget(m_stackedWidget);
    
    // Create views
    m_homeView = new HomeView(m_stackedWidget);
    m_projectsView = new ProjectsView(m_dbManager, m_stackedWidget);
    m_managerView = new ManagerView(m_dbManager, m_stackedWidget);
    m_tagsView = new TagsView(m_stackedWidget);
    m_settingsView = new SettingsView(m_stackedWidget);
    
    // Add views to stacked widget
    m_stackedWidget->addWidget(m_homeView);
    m_stackedWidget->addWidget(m_projectsView);
    m_stackedWidget->addWidget(m_managerView);
    m_stackedWidget->addWidget(m_tagsView);
    m_stackedWidget->addWidget(m_settingsView);
    
    // Connect signals
    connect(m_sidebar, &SidebarWidget::viewChanged, 
            this, &MainWindow::onViewChanged);
    connect(m_sidebar, &SidebarWidget::clearSelections,
            this, &MainWindow::onClearSelections);
    connect(m_projectsView, &ProjectsView::projectSelected,
            this, &MainWindow::onProjectSelected);
    
    // Show home view by default
    m_stackedWidget->setCurrentWidget(m_homeView);
}

void MainWindow::applyStyles()
{
    // Load external stylesheet
    QFile file(":/styles/white-theme.qss");
    if (file.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream stream(&file);
        QString styleSheet = stream.readAll();
        qApp->setStyleSheet(styleSheet);
        file.close();
    } else {
        // Fallback to inline styles
        setStyleSheet(
            "QMainWindow {"
            "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
            "        stop:0 #667eea, stop:1 #764ba2);"
            "}"
            "QWidget#centralWidget {"
            "    background: rgba(255, 255, 255, 0.9);"
            "}"
        );
    }
    
    m_centralWidget->setObjectName("centralWidget");
}

void MainWindow::onViewChanged(const QString &viewName)
{
    if (viewName == "home") {
        m_stackedWidget->setCurrentWidget(m_homeView);
    } else if (viewName == "projects") {
        m_stackedWidget->setCurrentWidget(m_projectsView);
    } else if (viewName == "manager") {
        m_stackedWidget->setCurrentWidget(m_managerView);
    } else if (viewName == "tags") {
        m_stackedWidget->setCurrentWidget(m_tagsView);
    } else if (viewName == "settings") {
        m_stackedWidget->setCurrentWidget(m_settingsView);
    }
}

void MainWindow::onProjectSelected(qint64 projectId)
{
    m_currentProjectId = projectId;
    m_hasProjectSelected = (projectId >= 0);
    m_sidebar->setProjectSelected(m_hasProjectSelected);
    
    // Load project database
    if (m_hasProjectSelected) {
        if (m_dbManager->loadGameDatabase(projectId)) {
            // Load project in manager view
            m_managerView->loadProject(projectId);
            
            // Switch to manager view
            m_stackedWidget->setCurrentWidget(m_managerView);
            
            // Update sidebar to show manager as active
            m_sidebar->setActiveView("manager");
        }
    }
}

void MainWindow::onClearSelections()
{
    // Clear any selections in current view
    // This will be expanded later
}
