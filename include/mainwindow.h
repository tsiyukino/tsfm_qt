#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QHBoxLayout>
#include "databasemanager.h"

// Forward declarations for views
class SidebarWidget;
class HomeView;
class ProjectsView;
class ManagerView;
class TagsView;
class SettingsView;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onViewChanged(const QString &viewName);
    void onProjectSelected(qint64 projectId);
    void onClearSelections();

private:
    void setupUI();
    void applyStyles();
    
    // Central layout
    QWidget *m_centralWidget;
    QHBoxLayout *m_mainLayout;
    
    // Sidebar and views
    SidebarWidget *m_sidebar;
    QStackedWidget *m_stackedWidget;
    
    // View widgets
    HomeView *m_homeView;
    ProjectsView *m_projectsView;
    ManagerView *m_managerView;
    TagsView *m_tagsView;
    SettingsView *m_settingsView;
    
    // Database manager
    DatabaseManager *m_dbManager;
    
    // Current state
    qint64 m_currentProjectId;
    bool m_hasProjectSelected;
};

#endif // MAINWINDOW_H
