#include "sidebarwidget.h"

SidebarWidget::SidebarWidget(QWidget *parent)
    : QWidget(parent)
    , m_currentView("home")
    , m_hasProjectSelected(false)
{
    setupUI();
}

void SidebarWidget::setupUI()
{
    setMinimumWidth(240);
    setMaximumWidth(240);
    setStyleSheet(
        "SidebarWidget {"
        "    background-color: #ffffff;"
        "    border-right: 1px solid #e0e0e0;"
        "}"
    );
    
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);
    
    // Header with logo
    QWidget *headerWidget = new QWidget(this);
    headerWidget->setMinimumHeight(60);
    headerWidget->setStyleSheet("border-bottom: 1px solid #e0e0e0;");
    QHBoxLayout *headerLayout = new QHBoxLayout(headerWidget);
    
    m_logoLabel = new QLabel("File Manager", headerWidget);
    m_logoLabel->setStyleSheet(
        "font-size: 18px;"
        "font-weight: bold;"
        "color: #333333;"
        "padding: 16px;"
    );
    headerLayout->addWidget(m_logoLabel);
    
    m_mainLayout->addWidget(headerWidget);
    
    // Navigation area
    m_navWidget = new QWidget(this);
    m_navLayout = new QVBoxLayout(m_navWidget);
    m_navLayout->setContentsMargins(8, 12, 8, 12);
    m_navLayout->setSpacing(4);
    
    createNavButton("Home", "home", m_navLayout, false);
    createNavButton("Projects", "projects", m_navLayout, false);
    
    // Divider
    QFrame *divider = new QFrame(m_navWidget);
    divider->setFrameShape(QFrame::HLine);
    divider->setStyleSheet("background-color: #e0e0e0; margin: 8px 16px;");
    divider->setMaximumHeight(1);
    m_navLayout->addWidget(divider);
    
    createNavButton("File Manager", "manager", m_navLayout, true);
    createNavButton("Tags", "tags", m_navLayout, true);
    
    m_navLayout->addStretch();
    
    m_mainLayout->addWidget(m_navWidget);
    
    // Footer with settings
    m_footerWidget = new QWidget(this);
    m_footerWidget->setStyleSheet("border-top: 1px solid rgba(0, 0, 0, 0.1);");
    QVBoxLayout *footerLayout = new QVBoxLayout(m_footerWidget);
    footerLayout->setContentsMargins(8, 12, 8, 12);
    
    createNavButton("Settings", "settings", footerLayout, false);
    
    m_mainLayout->addWidget(m_footerWidget);
}

void SidebarWidget::createNavButton(const QString &text, const QString &viewName, 
                                   QVBoxLayout *layout, bool requiresProject)
{
    QPushButton *btn = new QPushButton(text, this);
    btn->setProperty("viewName", viewName);
    btn->setProperty("requiresProject", requiresProject);
    btn->setCheckable(true);
    btn->setChecked(viewName == m_currentView);
    
    btn->setStyleSheet(
        "QPushButton {"
        "    text-align: left;"
        "    padding: 12px 16px;"
        "    border: none;"
        "    border-radius: 8px;"
        "    background-color: transparent;"
        "    font-size: 14px;"
        "    color: #333333;"
        "}"
        "QPushButton:hover {"
        "    background-color: rgba(103, 126, 234, 0.1);"
        "}"
        "QPushButton:checked {"
        "    background-color: rgba(103, 126, 234, 0.15);"
        "    color: #667eea;"
        "    font-weight: 500;"
        "}"
        "QPushButton:disabled {"
        "    color: #cccccc;"
        "    background-color: transparent;"
        "}"
    );
    
    layout->addWidget(btn);
    
    // Store button reference
    m_navButtons.append(qMakePair(btn, requiresProject));
    
    // Update enabled state
    if (requiresProject) {
        btn->setEnabled(m_hasProjectSelected);
    }
    
    connect(btn, &QPushButton::clicked, this, &SidebarWidget::onNavButtonClicked);
}

void SidebarWidget::onNavButtonClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    
    QString viewName = btn->property("viewName").toString();
    bool requiresProject = btn->property("requiresProject").toBool();
    
    // Don't allow navigation to project-required views without a project
    if (requiresProject && !m_hasProjectSelected) {
        btn->setChecked(false);
        return;
    }
    
    // Update all buttons
    for (auto &pair : m_navButtons) {
        QPushButton *navBtn = pair.first;
        if (navBtn != btn) {
            navBtn->setChecked(false);
        }
    }
    
    m_currentView = viewName;
    emit clearSelections();
    emit viewChanged(viewName);
}

void SidebarWidget::setProjectSelected(bool selected)
{
    m_hasProjectSelected = selected;
    
    // Update all buttons that require a project
    for (auto &pair : m_navButtons) {
        QPushButton *btn = pair.first;
        bool requiresProject = pair.second;
        
        if (requiresProject) {
            btn->setEnabled(selected);
        }
    }
}

void SidebarWidget::setActiveView(const QString &viewName)
{
    m_currentView = viewName;
    
    // Update all button states
    for (auto &pair : m_navButtons) {
        QPushButton *btn = pair.first;
        QString btnView = btn->property("viewName").toString();
        
        btn->setChecked(btnView == viewName);
    }
}
