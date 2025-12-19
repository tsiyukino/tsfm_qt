#ifndef MANAGERVIEW_H
#define MANAGERVIEW_H

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTreeWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QSplitter>
#include <QTextEdit>
#include <QCheckBox>
#include <QScrollArea>
#include <QFrame>
#include <QPropertyAnimation>
#include <QGraphicsDropShadowEffect>
#include <QCompleter>
#include "datastructures.h"
#include "databasemanager.h"

// Style constants
namespace Style {
    constexpr int HEADER_HEIGHT = 48;
    constexpr int FOOTER_HEIGHT = 48;
    constexpr int FILE_ITEM_HEIGHT = 70;
    constexpr int PREVIEW_HEIGHT = 200;
    constexpr int NOTES_MIN_HEIGHT = 120;
    
    constexpr int CHECKBOX_SIZE = 16;
    constexpr int ICON_SIZE = 18;
    
    const QString PRIMARY_PURPLE = "#667eea";
    const QString ENABLED_GREEN = "#27ae60";
    const QString TEXT_PRIMARY = "#333333";
    const QString TEXT_SECONDARY = "#666666";
}

class FileItem : public QFrame
{
    Q_OBJECT

public:
    explicit FileItem(const Mod &mod, QWidget *parent = nullptr);
    
    qint64 getFileId() const { return m_mod.id; }
    bool isChecked() const;
    void setChecked(bool checked);
    void setSelected(bool selected);
    void updateContent(const Mod &mod);

signals:
    void clicked(qint64 fileId);
    void checkStateChanged(qint64 fileId, bool checked);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void setupUI();
    void updateStyle();
    
    Mod m_mod;
    QCheckBox *m_checkbox;
    QLabel *m_nameLabel;
    QLabel *m_pathLabel;
    QLabel *m_statusBadge;
    QWidget *m_tagsContainer;
    bool m_selected;
    bool m_hovered;
};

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
    
    void loadFiles(const QVector<Mod> &mods, const QVector<Category> &categories, qint64 categoryId);
    QVector<qint64> getCheckedFileIds() const;
    qint64 getCurrentFileId() const { return m_currentFileId; }
    void clearSelection();
    void clearChecked();
    void selectAll();

signals:
    void fileSelected(qint64 fileId);
    void fileChecked(qint64 fileId, bool checked);

private slots:
    void onSearchChanged(const QString &text);
    void onFileItemClicked(qint64 fileId);
    void onFileItemChecked(qint64 fileId, bool checked);
    void onSelectAllToggled(bool checked);

private:
    void setupUI();
    void updateFileList();
    QVector<qint64> getAllSubcategoryIds(qint64 categoryId, const QVector<Category> &categories);
    void updateSelectAllCheckbox();
    
    QVBoxLayout *m_layout;
    QWidget *m_searchContainer;
    QCheckBox *m_selectAllCheckbox;
    QLineEdit *m_searchEdit;
    QScrollArea *m_scrollArea;
    QWidget *m_scrollContent;
    QVBoxLayout *m_scrollLayout;
    
    QVector<Mod> m_allFiles;
    QVector<Category> m_allCategories;
    qint64 m_currentCategoryId;
    qint64 m_currentFileId;
    QString m_searchQuery;
    QVector<FileItem*> m_fileItems;
    bool m_updatingCheckboxes;
};

class FileDetailsPanel : public QWidget
{
    Q_OBJECT

public:
    explicit FileDetailsPanel(QWidget *parent = nullptr);
    
    void showFileDetails(const Mod &file, const QVector<QString> &allTags);
    void clear();

signals:
    void notesChanged(const QString &notes);
    void nameChanged(const QString &newName);
    void tagsChanged(const QVector<QString> &tags);
    void previewUploadRequested();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void onEditNameClicked();
    void onNameEditFinished();
    void onPreviewClicked();
    void onAddTagClicked();

private:
    void setupUI();
    void updateTagsDisplay();
    
    QScrollArea *m_scrollArea;
    QWidget *m_scrollContent;
    
    QWidget *m_nameContainer;
    QLabel *m_nameLabel;
    QPushButton *m_editNameBtn;
    QLineEdit *m_nameEdit;
    
    QLabel *m_previewLabel;
    QLabel *m_previewHintLabel;
    
    QLineEdit *m_tagInput;
    QWidget *m_tagChipsContainer;
    QVBoxLayout *m_tagChipsLayout;
    
    QTextEdit *m_notesEdit;
    QLabel *m_emptyLabel;
    
    Mod m_currentMod;
    QVector<QString> m_allTags;
    QVector<QString> m_currentTags;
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
    void onFileChecked(qint64 fileId, bool checked);
    void onAddCategory();
    void onDeleteCategory();
    void onAddFile();
    void onDeleteFile();
    void onToggleFile();
    void onBulkEnable();
    void onBulkDisable();
    void onBulkDelete();
    void onMoveTo();
    void onNotesChanged(const QString &notes);
    void onNameChanged(const QString &newName);
    void onTagsChanged(const QVector<QString> &tags);
    void onPreviewUploadRequested();

private:
    void setupUI();
    void loadData();
    void saveData();
    void updateButtonStates();
    void togglePreviewPanel();
    QString getButtonStyle() const;
    
    DatabaseManager *m_dbManager;
    qint64 m_currentProjectId;
    qint64 m_currentCategoryId;
    qint64 m_currentFileId;
    QVector<qint64> m_checkedFileIds;
    bool m_previewVisible;
    
    QSplitter *m_splitter;
    
    QWidget *m_leftPanel;
    CategoryTreeWidget *m_categoryTree;
    QPushButton *m_addCategoryBtn;
    QPushButton *m_deleteCategoryBtn;
    
    QWidget *m_middlePanel;
    QPushButton *m_moveToBtn;
    FileListWidget *m_fileList;
    QLabel *m_bulkInfoLabel;
    QPushButton *m_addFileBtn;
    QPushButton *m_toggleFileBtn;
    QPushButton *m_bulkEnableBtn;
    QPushButton *m_bulkDisableBtn;
    QPushButton *m_deleteFileBtn;
    QPushButton *m_bulkDeleteBtn;
    
    QWidget *m_rightPanel;
    FileDetailsPanel *m_detailsPanel;
};

#endif // MANAGERVIEW_H
