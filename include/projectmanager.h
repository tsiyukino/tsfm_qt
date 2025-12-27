#ifndef PROJECTMANAGER_H
#define PROJECTMANAGER_H

#include <QObject>
#include <QVariantList>
#include <QVariantMap>
#include <QVector>
#include <QSet>
#include "databasemanager.h"

class ProjectManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList projects READ projects NOTIFY projectsChanged)
    Q_PROPERTY(QVariantList categories READ categories NOTIFY categoriesChanged)
    Q_PROPERTY(QVariantList files READ files NOTIFY filesChanged)
    Q_PROPERTY(QVariantMap currentFile READ currentFile NOTIFY currentFileChanged)
    Q_PROPERTY(qint64 currentProjectId READ currentProjectId WRITE setCurrentProjectId NOTIFY currentProjectIdChanged)
    Q_PROPERTY(qint64 currentCategoryId READ currentCategoryId WRITE setCurrentCategoryId NOTIFY currentCategoryIdChanged)

public:
    explicit ProjectManager(QObject *parent = nullptr);

    QVariantList projects() const;
    QVariantList categories() const;
    QVariantList files() const;
    QVariantMap currentFile() const;
    qint64 currentProjectId() const { return m_currentProjectId; }
    qint64 currentCategoryId() const { return m_currentCategoryId; }

    void setCurrentProjectId(qint64 id);
    void setCurrentCategoryId(qint64 id);

    Q_INVOKABLE void loadProjects();
    Q_INVOKABLE void loadProject(qint64 projectId);
    Q_INVOKABLE void createProject(const QVariantMap &projectData);
    Q_INVOKABLE void updateProject(qint64 projectId, const QVariantMap &projectData);
    Q_INVOKABLE void deleteProject(qint64 projectId);

    Q_INVOKABLE void loadCategories();
    Q_INVOKABLE void createCategory(const QString &name, qint64 parentId);
    Q_INVOKABLE void deleteCategory(qint64 categoryId);
    Q_INVOKABLE void toggleCategory(qint64 categoryId);

    Q_INVOKABLE void loadFiles(qint64 categoryId);
    Q_INVOKABLE void createFile(const QString &name, qint64 categoryId);
    Q_INVOKABLE void updateFile(qint64 fileId, const QVariantMap &fileData);
    Q_INVOKABLE void deleteFile(qint64 fileId);
    Q_INVOKABLE void toggleFile(qint64 fileId);
    Q_INVOKABLE void selectFile(qint64 fileId);

    Q_INVOKABLE void bulkEnable(const QVariantList &fileIds);
    Q_INVOKABLE void bulkDisable(const QVariantList &fileIds);
    Q_INVOKABLE void bulkDelete(const QVariantList &fileIds);
    Q_INVOKABLE void moveFiles(const QVariantList &fileIds, qint64 targetCategoryId);

signals:
    void projectsChanged();
    void categoriesChanged();
    void filesChanged();
    void currentFileChanged();
    void currentProjectIdChanged();
    void currentCategoryIdChanged();
    void errorOccurred(const QString &message);

private:
    DatabaseManager *m_dbManager;
    qint64 m_currentProjectId;
    qint64 m_currentCategoryId;
    qint64 m_currentFileId;

    QVariantMap projectToVariant(const Project &project) const;
    QVariantMap categoryToVariant(const Category &category) const;
    QVariantMap fileToVariant(const Mod &file) const;
};

#endif // PROJECTMANAGER_H
