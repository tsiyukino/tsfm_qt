#ifndef SIDEBARWIDGET_H
#define SIDEBARWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QPropertyAnimation>
#include <QIcon>
#include <QColor>
#include <QGraphicsOpacityEffect>

class SidebarWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SidebarWidget(QWidget *parent = nullptr);
    
    void setCurrentView(const QString &viewName);
    void setActiveView(const QString &viewName);
    void setProjectSelected(bool selected);
    bool isCollapsed() const { return m_collapsed; }
    
public slots:
    void toggleCollapse();
    void clearSelections();

private slots:
    // Direct slots for each button - NO LAMBDA ISSUES
    void onHomeClicked();
    void onGamesClicked();
    void onManagerClicked();
    void onTagsClicked();
    void onSettingsClicked();
    
signals:
    void viewChanged(const QString &viewName);
    void collapseStateChanged(bool collapsed);

private:
    void setupUI();
    void createNavButton(const QString &iconPath, const QString &text, const QString &viewName);
    void updateButtonStyles();
    void animateCollapse();
    QString getNavButtonStyle(bool isActive, bool isCollapsed) const;
    QIcon colorizeIcon(const QString &iconPath, const QColor &color);
    
    QVBoxLayout *m_mainLayout;
    QWidget *m_headerWidget;
    QLabel *m_logoLabel;
    QPushButton *m_collapseBtn;
    
    QWidget *m_navContainer;
    QVBoxLayout *m_navLayout;
    
    QWidget *m_footerWidget;
    QPushButton *m_settingsBtn;
    
    QVector<QPushButton*> m_navButtons;
    QMap<QPushButton*, QString> m_buttonViewMap;
    QString m_currentView;
    
    bool m_collapsed;
    bool m_projectSelected;
    QPropertyAnimation *m_collapseAnimation;
    
    static constexpr int EXPANDED_WIDTH = 240;
    static constexpr int COLLAPSED_WIDTH = 60;
};

#endif // SIDEBARWIDGET_H
