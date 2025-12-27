import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

Dialog {
    id: dialog
    title: "Create New Project"
    modal: true
    anchors.centerIn: parent
    width: 500
    
    ColumnLayout {
        anchors.fill: parent
        spacing: 16
        
        Label {
            text: "Project Name:"
        }
        
        TextField {
            id: nameField
            Layout.fillWidth: true
            placeholderText: "Enter project name"
        }
        
        Label {
            text: "Description:"
        }
        
        TextArea {
            id: descField
            Layout.fillWidth: true
            Layout.preferredHeight: 80
            placeholderText: "Enter description"
        }
        
        Label {
            text: "Project Type:"
        }
        
        ComboBox {
            id: typeCombo
            Layout.fillWidth: true
            model: ["file", "mod", "plugin"]
            currentIndex: 0
        }
        
        Label {
            text: "Root Folder:"
        }
        
        RowLayout {
            Layout.fillWidth: true
            
            TextField {
                id: folderField
                Layout.fillWidth: true
                placeholderText: "Select folder"
                readOnly: true
            }
            
            Button {
                text: "Browse"
                onClicked: folderDialog.open()
            }
        }
    }
    
    standardButtons: Dialog.Ok | Dialog.Cancel
    
    onAccepted: {
        var projectData = {
            "name": nameField.text,
            "description": descField.text,
            "projectTypeId": typeCombo.currentText,
            "rootFolder": folderField.text
        }
        projectManager.createProject(projectData)
        nameField.text = ""
        descField.text = ""
        folderField.text = ""
        typeCombo.currentIndex = 0
    }
    
    FolderDialog {
        id: folderDialog
        onAccepted: {
            folderField.text = selectedFolder.toString().replace("file:///", "")
        }
    }
}
