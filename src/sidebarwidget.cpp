#include "sidebarwidget.h"
#include <QGraphicsDropShadowEffect>
#include <QPainter>
#include <QPixmap>
#include <QDebug>

SidebarWidget::SidebarWidget(QWidget *parent)
    : QWidget(parent)
    , m_currentView("home")
    , m_collapsed(false)
    , m_projectSelected(false)
{
    setupUI();
}

QIcon SidebarWidget::colorizeIcon(const QString &iconPath, const QColor &color)
{
    QPixmap pixmap(iconPath);
    if (pixmap.isNull()) {
        return QIcon();
    }
    
    QPixmap colored(pixmap.size());
    colored.fill(Qt::transparent);
    
    QPainter painter(&colored);
    painter.setCompositionMode(QPainter::CompositionMode_Source);
    painter.drawPixmap(0, 0, pixmap);
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(colored.rect(), color);
    painter.end();
    
    return QIcon(colored);
}

void SidebarWidget::setupUI()
{
    setFixedWidth(EXPANDED_WIDTH);
    setStyleSheet(
        "SidebarWidget {"
        "    background-color: rgba(255, 255, 255, 0.95);"
        "    border-right: 1px solid rgba(0, 0, 0, 0.1);"
        "}"
    );
    
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(10);
    shadow->setColor(QColor(0, 0, 0, 13));
    shadow->setOffset(2, 0);
    setGraphicsEffect(shadow);
    
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);
    
    // Header
    m_headerWidget = new QWidget(this);
    m_headerWidget->setStyleSheet(
        "background-color: rgba(255, 255, 255, 0.6);"
        "border-bottom: 1px solid rgba(0, 0, 0, 0.1);"
    );
    m_headerWidget->setFixedHeight(48);
    
    QHBoxLayout *headerLayout = new QHBoxLayout(m_headerWidget);
    headerLayout->setContentsMargins(8, 0, 8, 0);
    headerLayout->setSpacing(8);
    
    // Collapse button on LEFT
    m_collapseBtn = new QPushButton(m_headerWidget);
    m_collapseBtn->setFixedSize(36, 36);
    m_collapseBtn->setIcon(colorizeIcon(":/icons/menu.svg", QColor(102, 126, 234)));
    m_collapseBtn->setIconSize(QSize(20, 20));
    m_collapseBtn->setStyleSheet(
        "QPushButton {"
        "    background: transparent;"
        "    border: none;"
        "    border-radius: 8px;"
        "}"
        "QPushButton:hover {"
        "    background-color: rgba(103, 126, 234, 0.1);"
        "}"
    );
    m_collapseBtn->setCursor(Qt::PointingHandCursor);
    connect(m_collapseBtn, &QPushButton::clicked, this, &SidebarWidget::toggleCollapse);
    headerLayout->addWidget(m_collapseBtn);
    
    // Title
    m_logoLabel = new QLabel("File Manager", m_headerWidget);
    m_logoLabel->setStyleSheet(
        "font-weight: 700;"
        "font-size: 18px;"
        "color: #667eea;"
        "background: transparent;"
        "border: none;"
    );
    headerLayout->addWidget(m_logoLabel);
    headerLayout->addStretch();
    
    m_mainLayout->addWidget(m_headerWidget);
    
    // Navigation container - CRITICAL: Set proper geometry
    m_navContainer = new QWidget(this);
    m_navLayout = new QVBoxLayout(m_navContainer);
    m_navLayout->setContentsMargins(6, 8, 6, 8);
    m_navLayout->setSpacing(4);
    
    // Create buttons - EACH button gets its own slot
    createNavButton(":/icons/home.svg", "Home", "home");
    createNavButton(":/icons/games.svg", "Games", "games");
    createNavButton(":/icons/folder.svg", "File Manager", "manager");
    createNavButton(":/icons/tag.svg", "Tags", "tags");
    
    m_navLayout->addStretch();
    m_mainLayout->addWidget(m_navContainer, 1);
    
    // Footer
    m_footerWidget = new QWidget(this);
    m_footerWidget->setStyleSheet(
        "background-color: rgba(255, 255, 255, 0.6);"
        "border-top: 1px solid rgba(0, 0, 0, 0.1);"
    );
    m_footerWidget->setFixedHeight(48);
    
    QHBoxLayout *footerLayout = new QHBoxLayout(m_footerWidget);
    footerLayout->setContentsMargins(6, 0, 6, 0);
    
    m_settingsBtn = new QPushButton(m_footerWidget);
    m_settingsBtn->setFixedHeight(40);
    m_settingsBtn->setIcon(colorizeIcon(":/icons/settings.svg", QColor(102, 126, 234)));
    m_settingsBtn->setIconSize(QSize(20, 20));
    m_settingsBtn->setText("Settings");
    m_settingsBtn->setStyleSheet(getNavButtonStyle(false, false));
    m_settingsBtn->setCursor(Qt::PointingHandCursor);
    connect(m_settingsBtn, &QPushButton::clicked, this, &SidebarWidget::onSettingsClicked);
    footerLayout->addWidget(m_settingsBtn);
    
    m_mainLayout->addWidget(m_footerWidget);
    
    // Setup animation
    m_collapseAnimation = new QPropertyAnimation(this, "minimumWidth");
    m_collapseAnimation->setDuration(300);
    m_collapseAnimation->setEasingCurve(QEasingCurve::InOutCubic);
    
    updateButtonStyles();
}

void SidebarWidget::createNavButton(const QString &iconPath, const QString &text, const QString &viewName)
{
    QPushButton *btn = new QPushButton(m_navContainer);
    btn->setObjectName(viewName);  // For debugging
    btn->setFixedHeight(44);
    btn->setIcon(colorizeIcon(iconPath, QColor(102, 126, 234)));
    btn->setIconSize(QSize(20, 20));
    btn->setText(text);
    btn->setStyleSheet(getNavButtonStyle(viewName == m_currentView, false));
    btn->setCursor(Qt::PointingHandCursor);
    
    // Disable manager and tags when no project
    if (viewName == "manager" || viewName == "tags") {
        btn->setEnabled(m_projectSelected);
    }
    
    // CRITICAL FIX: Use direct slot connection, not lambda
    if (viewName == "home") {
        connect(btn, &QPushButton::clicked, this, &SidebarWidget::onHomeClicked);
    } else if (viewName == "games") {
        connect(btn, &QPushButton::clicked, this, &SidebarWidget::onGamesClicked);
    } else if (viewName == "manager") {
        connect(btn, &QPushButton::clicked, this, &SidebarWidget::onManagerClicked);
    } else if (viewName == "tags") {
        connect(btn, &QPushButton::clicked, this, &SidebarWidget::onTagsClicked);
    }
    
    m_navButtons.append(btn);
    m_buttonViewMap[btn] = viewName;
    m_navLayout->addWidget(btn);
}

// Direct slot implementations - NO LAMBDA ISSUES
void SidebarWidget::onHomeClicked()
{
    qDebug() << "HOME BUTTON CLICKED";
    m_currentView = "home";
    updateButtonStyles();
    emit viewChanged("home");
}

void SidebarWidget::onGamesClicked()
{
    // Multiple debug statements to trace execution
    qDebug() << "=== GAMES BUTTON CLICKED ===";
    qDebug() << "Old view:" << m_currentView;
    m_currentView = "games";
    qDebug() << "New view:" << m_currentView;
    updateButtonStyles();
    qDebug() << "About to emit viewChanged(games)";
    emit viewChanged("games");
    qDebug() << "Signal emitted successfully";
}

void SidebarWidget::onManagerClicked()
{
    qDebug() << "MANAGER BUTTON CLICKED";
    m_currentView = "manager";
    updateButtonStyles();
    emit viewChanged("manager");
}

void SidebarWidget::onTagsClicked()
{
    qDebug() << "TAGS BUTTON CLICKED";
    m_currentView = "tags";
    updateButtonStyles();
    emit viewChanged("tags");
}

void SidebarWidget::onSettingsClicked()
{
    qDebug() << "SETTINGS BUTTON CLICKED";
    m_currentView = "settings";
    updateButtonStyles();
    emit viewChanged("settings");
}

QString SidebarWidget::getNavButtonStyle(bool isActive, bool isCollapsed) const
{
    if (isCollapsed) {
        return
            "QPushButton {"
            "    background: transparent;"
            "    border: none;"
            "    border-radius: 8px;"
            "    padding: 0px;"
            "    min-width: 44px;"
            "    max-width: 44px;"
            "}"
            "QPushButton:hover:enabled {"
            "    background-color: rgba(103, 126, 234, 0.1);"
            "}"
            "QPushButton:disabled {"
            "    opacity: 0.4;"
            "}";
    }
    
    if (isActive) {
        return
            "QPushButton {"
            "    background-color: rgba(103, 126, 234, 0.15);"
            "    color: #667eea;"
            "    border: none;"
            "    border-radius: 8px;"
            "    padding: 8px 12px;"
            "    text-align: left;"
            "    font-size: 14px;"
            "    font-weight: 500;"
            "}"
            "QPushButton:hover {"
            "    background-color: rgba(103, 126, 234, 0.2);"
            "}"
            "QPushButton:disabled {"
            "    opacity: 0.4;"
            "}";
    } else {
        return
            "QPushButton {"
            "    background: transparent;"
            "    color: #666666;"
            "    border: none;"
            "    border-radius: 8px;"
            "    padding: 8px 12px;"
            "    text-align: left;"
            "    font-size: 14px;"
            "}"
            "QPushButton:hover:enabled {"
            "    background-color: rgba(103, 126, 234, 0.1);"
            "    color: #333333;"
            "}"
            "QPushButton:disabled {"
            "    opacity: 0.4;"
            "}";
    }
}

void SidebarWidget::updateButtonStyles()
{
    for (QPushButton *btn : m_navButtons) {
        QString viewName = m_buttonViewMap[btn];
        btn->setStyleSheet(getNavButtonStyle(viewName == m_currentView, m_collapsed));
        
        if (viewName == "manager" || viewName == "tags") {
            btn->setEnabled(m_projectSelected);
        }
    }
}

void SidebarWidget::setCurrentView(const QString &viewName)
{
    if (m_currentView != viewName) {
        m_currentView = viewName;
        updateButtonStyles();
    }
}

void SidebarWidget::setActiveView(const QString &viewName)
{
    setCurrentView(viewName);
}

void SidebarWidget::setProjectSelected(bool selected)
{
    m_projectSelected = selected;
    updateButtonStyles();
}

void SidebarWidget::clearSelections()
{
}

void SidebarWidget::toggleCollapse()
{
    m_collapsed = !m_collapsed;
    animateCollapse();
    emit collapseStateChanged(m_collapsed);
}

void SidebarWidget::animateCollapse()
{
    int targetWidth = m_collapsed ? COLLAPSED_WIDTH : EXPANDED_WIDTH;
    
    m_collapseAnimation->stop();
    m_collapseAnimation->setStartValue(width());
    m_collapseAnimation->setEndValue(targetWidth);
    m_collapseAnimation->start();
    
    for (QPushButton *btn : m_navButtons) {
        QString viewName = m_buttonViewMap[btn];
        
        if (m_collapsed) {
            btn->setFixedSize(44, 44);
            btn->setText("");
            btn->setStyleSheet(getNavButtonStyle(false, true));
        } else {
            btn->setFixedHeight(44);
            btn->setMinimumWidth(0);
            btn->setMaximumWidth(QWIDGETSIZE_MAX);
            
            QString buttonText = viewName == "home" ? "Home" :
                               viewName == "games" ? "Games" :
                               viewName == "manager" ? "File Manager" :
                               viewName == "tags" ? "Tags" : "";
            btn->setText(buttonText);
            btn->setStyleSheet(getNavButtonStyle(viewName == m_currentView, false));
        }
    }
    
    if (m_collapsed) {
        m_settingsBtn->setFixedSize(44, 44);
        m_settingsBtn->setText("");
        m_settingsBtn->setStyleSheet(getNavButtonStyle(false, true));
    } else {
        m_settingsBtn->setFixedHeight(40);
        m_settingsBtn->setMinimumWidth(0);
        m_settingsBtn->setMaximumWidth(QWIDGETSIZE_MAX);
        m_settingsBtn->setText("Settings");
        m_settingsBtn->setStyleSheet(getNavButtonStyle(false, false));
    }
    
    if (m_collapsed) {
        QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(m_logoLabel);
        m_logoLabel->setGraphicsEffect(effect);
        
        QPropertyAnimation *fade = new QPropertyAnimation(effect, "opacity");
        fade->setDuration(150);
        fade->setStartValue(1.0);
        fade->setEndValue(0.0);
        connect(fade, &QPropertyAnimation::finished, this, [this]() {
            m_logoLabel->setVisible(false);
        });
        fade->start(QAbstractAnimation::DeleteWhenStopped);
        
        m_collapseBtn->setIcon(colorizeIcon(":/icons/menu-open.svg", QColor(102, 126, 234)));
    } else {
        m_logoLabel->setVisible(true);
        QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(m_logoLabel);
        m_logoLabel->setGraphicsEffect(effect);
        
        QPropertyAnimation *fade = new QPropertyAnimation(effect, "opacity");
        fade->setDuration(150);
        fade->setStartValue(0.0);
        fade->setEndValue(1.0);
        fade->start(QAbstractAnimation::DeleteWhenStopped);
        
        m_collapseBtn->setIcon(colorizeIcon(":/icons/menu.svg", QColor(102, 126, 234)));
    }
    
    setFixedWidth(targetWidth);
    setMaximumWidth(targetWidth);
}
