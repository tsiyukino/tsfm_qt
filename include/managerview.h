#ifndef MANAGERVIEW_H
#define MANAGERVIEW_H

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTreeWidget>
#include <QListWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QSplitter>
#include <QTextEdit>
#include "datastructures.h"
#include "databasemanager.h"

class CategoryTreeWidget : public QTreeWidget
{
    Q_OBJECT

public:
    explicit CategoryTreeWidget(QWidget *parent = nullptr);
    
    void loadCategories(const QVector<Category> &categories);
    qint64 getSelectedCategoryId() const;
    void selectCategory(qint64 categoryId);

signals:
    void categorySelected(qint64 categoryId);

private slots:
    void onItemClicked(QTreeWidgetItem *item, int column);

private:
    void buildTree(const QVector<Category> &categories, qint64 parentId, QTreeWidgetItem *parentItem);
    QTreeWidgetItem* findItemById(qint64 id, QTreeWidgetItem *parent = nullptr);
};

class FileListWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FileListWidget(QWidget *parent = nullptr);
    
    void loadFiles(const QVector<Mod> &mods, qint64 categoryId);
    QVector<qint64> getSelectedFileIds() const;
    qint64 getSelectedFileId() const;
    void clearSelection();

signals:
    void fileSelected(qint64 fileId);
    void fileDoubleClicked(qint64 fileId);

private slots:
    void onItemClicked(QListWidgetItem *item);
    void onItemDoubleClicked(QListWidgetItem *item);
    void onSearchChanged(const QString &text);

private:
    void setupUI();
    void updateFileList();
    
    QVBoxLayout *m_layout;
    QLineEdit *m_searchEdit;
    QListWidget *m_listWidget;
    
    QVector<Mod> m_allFiles;
    qint64 m_currentCategoryId;
    QString m_searchQuery;
};

class FileDetailsPanel : public QWidget
{
    Q_OBJECT

public:
    explicit FileDetailsPanel(QWidget *parent = nullptr);
    
    void showFileDetails(const Mod &file, const QString &categoryName = "");
    void clear();

signals:
    void notesChanged(const QString &notes);

private:
    void setupUI();
    
    QVBoxLayout *m_layout;
    QLabel *m_nameLabel;
    QLabel *m_statusLabel;
    QLabel *m_categoryLabel;
    QTextEdit *m_notesEdit;
    QLabel *m_emptyLabel;
};

class ManagerView : public QWidget
{
    Q_OBJECT

public:
    explicit ManagerView(DatabaseManager *dbManager, QWidget *parent = nullptr);
    
    void loadProject(qint64 projectId);
    void refreshView();

signals:
    void fileSelected(qint64 fileId);

private slots:
    void onCategorySelected(qint64 categoryId);
    void onFileSelected(qint64 fileId);
    void onAddCategory();
    void onDeleteCategory();
    void onAddFile();
    void onDeleteFile();
    void onToggleFile();
    void onNotesChanged(const QString &notes);

private:
    void setupUI();
    void loadData();
    void saveData();
    
    DatabaseManager *m_dbManager;
    qint64 m_currentProjectId;
    qint64 m_currentCategoryId;
    qint64 m_currentFileId;
    
    QSplitter *m_splitter;
    
    // Left panel - Categories
    QWidget *m_leftPanel;
    CategoryTreeWidget *m_categoryTree;
    QPushButton *m_addCategoryBtn;
    QPushButton *m_deleteCategoryBtn;
    
    // Middle panel - Files
    QWidget *m_middlePanel;
    FileListWidget *m_fileList;
    QPushButton *m_addFileBtn;
    QPushButton *m_deleteFileBtn;
    QPushButton *m_toggleFileBtn;
    
    // Right panel - File Details
    QWidget *m_rightPanel;
    FileDetailsPanel *m_detailsPanel;
};

#endif // MANAGERVIEW_H
