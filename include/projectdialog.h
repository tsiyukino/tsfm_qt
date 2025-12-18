#ifndef PROJECTDIALOG_H
#define PROJECTDIALOG_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLineEdit>
#include <QTextEdit>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QFrame>
#include <QFileDialog>
#include "datastructures.h"
#include "projecttype.h"

class ProjectTypeCard : public QFrame
{
    Q_OBJECT

public:
    explicit ProjectTypeCard(const ProjectType &type, QWidget *parent = nullptr);
    
    QString getTypeId() const { return m_type.id; }
    void setSelected(bool selected);
    bool isSelected() const { return m_selected; }

signals:
    void clicked();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    void setupUI();
    void updateStyle();
    
    ProjectType m_type;
    bool m_selected;
    bool m_hovered;
};

class ProjectDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ProjectDialog(QWidget *parent = nullptr, Project *project = nullptr);
    
    Project getProject() const { return m_project; }
    bool isEditMode() const { return m_editMode; }

private slots:
    void onBrowseRootFolder();
    void onUploadPreview();
    void onSave();

private:
    void setupUI();
    void loadProjectTypes();
    void updateFeaturesList();
    bool validateInput();
    
    bool m_editMode;
    Project m_project;
    QString m_selectedProjectTypeId;
    QString m_previewData;
    
    // UI elements
    QLineEdit *m_nameEdit;
    QTextEdit *m_descriptionEdit;
    QLineEdit *m_rootFolderEdit;
    QPushButton *m_browseButton;
    
    QWidget *m_projectTypeContainer;
    QHBoxLayout *m_projectTypeLayout;
    QVector<ProjectTypeCard*> m_typeCards;
    
    QLabel *m_previewLabel;
    QPushButton *m_uploadPreviewButton;
    
    QLabel *m_featuresLabel;
    
    QPushButton *m_saveButton;
    QPushButton *m_cancelButton;
};

#endif // PROJECTDIALOG_H
