#ifndef SIDEBARWIDGET_H
#define SIDEBARWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFrame>

class SidebarWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SidebarWidget(QWidget *parent = nullptr);
    
    void setProjectSelected(bool selected);
    void setActiveView(const QString &viewName);

signals:
    void viewChanged(const QString &viewName);
    void clearSelections();

private slots:
    void onNavButtonClicked();

private:
    void setupUI();
    void createNavButton(const QString &text, const QString &viewName, 
                        QVBoxLayout *layout, bool requiresProject = false);
    
    QVBoxLayout *m_mainLayout;
    QLabel *m_logoLabel;
    QWidget *m_navWidget;
    QVBoxLayout *m_navLayout;
    QWidget *m_footerWidget;
    
    QString m_currentView;
    bool m_hasProjectSelected;
    
    // Store nav buttons for enabling/disabling
    QVector<QPair<QPushButton*, bool>> m_navButtons; // button, requiresProject
};

#endif // SIDEBARWIDGET_H
