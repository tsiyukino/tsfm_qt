#ifndef PROJECTSVIEW_H
#define PROJECTSVIEW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QFrame>
#include "datastructures.h"
#include "databasemanager.h"

class ProjectCard : public QFrame
{
    Q_OBJECT

public:
    explicit ProjectCard(const Project &project, QWidget *parent = nullptr);
    
    qint64 getProjectId() const { return m_project.id; }
    
signals:
    void openProject(qint64 projectId);
    void editProject(qint64 projectId);

private:
    void setupUI();
    
    Project m_project;
    bool m_isHovered;
    
protected:
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
};

class ProjectsView : public QWidget
{
    Q_OBJECT

public:
    explicit ProjectsView(DatabaseManager *dbManager, QWidget *parent = nullptr);
    
    void refreshProjects();

signals:
    void projectSelected(qint64 projectId);

private slots:
    void onAddProject();
    void onOpenProject(qint64 projectId);
    void onEditProject(qint64 projectId);

private:
    void setupUI();
    void loadProjects();
    void clearProjectCards();
    
    DatabaseManager *m_dbManager;
    
    QVBoxLayout *m_mainLayout;
    QLabel *m_headerLabel;
    QScrollArea *m_scrollArea;
    QWidget *m_scrollContent;
    QGridLayout *m_gridLayout;
    QPushButton *m_addButton;
    
    QVector<ProjectCard*> m_projectCards;
};

#endif // PROJECTSVIEW_H
