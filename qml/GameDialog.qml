import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Dialogs

Rectangle {
    id: dialog
    anchors.fill: parent
    color: Qt.rgba(0, 0, 0, 0.5)
    visible: false
    z: 1000
    
    property string title: "Add Game"
    property bool isEditMode: false
    property var gameId: -1
    property string gameName: ""
    property string gameImagePath: ""
    property string gameDescription: ""
    
    function open() {
        console.log("GameDialog.open() - isEditMode:", isEditMode, "gameId:", gameId, "type:", typeof gameId)
        
        if (!isEditMode) {
            nameInput.text = ""
            imagePathInput.text = ""
            descriptionInput.text = ""
        } else {
            nameInput.text = gameName
            imagePathInput.text = gameImagePath
            descriptionInput.text = gameDescription
            console.log("Edit dialog opened with name:", gameName, "image:", gameImagePath)
        }
        visible = true
        nameInput.forceActiveFocus()
    }
    
    function close() {
        visible = false
    }
    
    function save() {
        if (nameInput.text.trim() === "") {
            console.log("Name is empty, cannot save")
            return
        }
        
        var projectData = {
            "name": nameInput.text.trim(),
            "image_path": imagePathInput.text.trim(),
            "description": descriptionInput.text.trim()
        }
        
        if (isEditMode) {
            console.log("Calling updateProject with ID:", gameId, "type:", typeof gameId, "data:", projectData)
            projectManager.updateProject(gameId, projectData)
        } else {
            console.log("Calling createProject with data:", projectData)
            projectManager.createProject(projectData)
        }
        close()
    }
    
    // Background - close on click
    MouseArea {
        anchors.fill: parent
        onClicked: dialog.close()
    }
    
    // Dialog box
    Rectangle {
        anchors.centerIn: parent
        width: 500
        height: 500
        color: "#ffffff"
        radius: 12
        
        // Prevent closing when clicking inside dialog
        MouseArea {
            anchors.fill: parent
            onClicked: {} // Block click propagation
        }
        
        ColumnLayout {
            anchors.fill: parent
            spacing: 0
            
            // Header
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 60
                color: "transparent"
                
                Rectangle {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    height: 1
                    color: Qt.rgba(0, 0, 0, 0.1)
                }
                
                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 24
                    anchors.rightMargin: 24
                    
                    Text {
                        text: dialog.title
                        font.family: "Segoe UI"
                        font.pixelSize: 20
                        font.weight: Font.Bold
                        color: "#333333"
                        Layout.fillWidth: true
                    }
                    
                    Rectangle {
                        width: 32
                        height: 32
                        color: closeMouseArea.containsMouse ? Qt.rgba(0, 0, 0, 0.05) : "transparent"
                        radius: 6
                        
                        Text {
                            anchors.centerIn: parent
                            text: "×"
                            font.pixelSize: 24
                            color: "#666666"
                        }
                        
                        MouseArea {
                            id: closeMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: dialog.close()
                        }
                    }
                }
            }
            
            // Body
            Flickable {
                Layout.fillWidth: true
                Layout.fillHeight: true
                contentHeight: bodyContent.height
                clip: true
                
                ColumnLayout {
                    id: bodyContent
                    width: parent.width
                    spacing: 20
                    
                    Item { height: 4 }
                    
                    // Game Name
                    ColumnLayout {
                        Layout.fillWidth: true
                        Layout.leftMargin: 24
                        Layout.rightMargin: 24
                        spacing: 8
                        
                        Text {
                            text: "Game Name *"
                            font.family: "Segoe UI"
                            font.pixelSize: 14
                            font.weight: Font.Medium
                            color: "#333333"
                        }
                        
                        Rectangle {
                            Layout.fillWidth: true
                            height: 44
                            color: Qt.rgba(255, 255, 255, 0.8)
                            border.width: nameInput.activeFocus ? 2 : 1
                            border.color: nameInput.activeFocus ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15)
                            radius: 8
                            
                            Behavior on border.color {
                                ColorAnimation { duration: 150 }
                            }
                            
                            TextInput {
                                id: nameInput
                                anchors.fill: parent
                                anchors.leftMargin: 16
                                anchors.rightMargin: 16
                                verticalAlignment: TextInput.AlignVCenter
                                font.family: "Segoe UI"
                                font.pixelSize: 14
                                color: "#333333"
                                selectByMouse: true
                                
                                Keys.onReturnPressed: dialog.save()
                                Keys.onEscapePressed: dialog.close()
                            }
                        }
                    }
                    
                    // Cover Image Path
                    ColumnLayout {
                        Layout.fillWidth: true
                        Layout.leftMargin: 24
                        Layout.rightMargin: 24
                        spacing: 8
                        
                        Text {
                            text: "Cover Image Path (Optional)"
                            font.family: "Segoe UI"
                            font.pixelSize: 14
                            font.weight: Font.Medium
                            color: "#333333"
                        }
                        
                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 8
                            
                            Rectangle {
                                Layout.fillWidth: true
                                height: 44
                                color: Qt.rgba(255, 255, 255, 0.8)
                                border.width: imagePathInput.activeFocus ? 2 : 1
                                border.color: imagePathInput.activeFocus ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15)
                                radius: 8
                                
                                TextInput {
                                    id: imagePathInput
                                    anchors.fill: parent
                                    anchors.leftMargin: 16
                                    anchors.rightMargin: 16
                                    verticalAlignment: TextInput.AlignVCenter
                                    font.family: "Segoe UI"
                                    font.pixelSize: 14
                                    color: "#333333"
                                    selectByMouse: true
                                }
                            }
                            
                            Rectangle {
                                implicitWidth: 80
                                implicitHeight: 36
                                color: browseMouseArea.containsMouse ? "#ffffff" : Qt.rgba(1, 1, 1, 0.8)
                                border.width: 1
                                border.color: browseMouseArea.containsMouse ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15)
                                radius: 6
                                
                                Text {
                                    anchors.centerIn: parent
                                    text: "Browse"
                                    font.family: "Segoe UI"
                                    font.pixelSize: 14
                                    font.weight: Font.Medium
                                    color: browseMouseArea.containsMouse ? "#4285f4" : "#4a4a4a"
                                }
                                
                                MouseArea {
                                    id: browseMouseArea
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: imageFileDialog.open()
                                }
                            }
                        }
                    }
                    
                    // Description
                    ColumnLayout {
                        Layout.fillWidth: true
                        Layout.leftMargin: 24
                        Layout.rightMargin: 24
                        spacing: 8
                        
                        Text {
                            text: "Description (Optional)"
                            font.family: "Segoe UI"
                            font.pixelSize: 14
                            font.weight: Font.Medium
                            color: "#333333"
                        }
                        
                        Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 120
                            color: Qt.rgba(255, 255, 255, 0.8)
                            border.width: descriptionInput.activeFocus ? 2 : 1
                            border.color: descriptionInput.activeFocus ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15)
                            radius: 8
                            
                            Flickable {
                                anchors.fill: parent
                                anchors.margins: 12
                                contentHeight: descriptionInput.contentHeight
                                clip: true
                                
                                TextEdit {
                                    id: descriptionInput
                                    width: parent.width
                                    font.family: "Segoe UI"
                                    font.pixelSize: 14
                                    color: "#333333"
                                    selectByMouse: true
                                    wrapMode: TextEdit.Wrap
                                }
                            }
                        }
                    }
                    
                    Item { height: 4 }
                }
            }
            
            // Footer
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 68
                color: "transparent"
                
                Rectangle {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top
                    height: 1
                    color: Qt.rgba(0, 0, 0, 0.1)
                }
                
                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 24
                    anchors.rightMargin: 24
                    spacing: 12
                    
                    Item { Layout.fillWidth: true }
                    
                    Rectangle {
                        implicitWidth: 80
                        implicitHeight: 36
                        color: cancelMouseArea.containsMouse ? "#ffffff" : Qt.rgba(1, 1, 1, 0.8)
                        border.width: 1
                        border.color: cancelMouseArea.containsMouse ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15)
                        radius: 6
                        
                        Text {
                            anchors.centerIn: parent
                            text: "Cancel"
                            font.family: "Segoe UI"
                            font.pixelSize: 14
                            font.weight: Font.Medium
                            color: cancelMouseArea.containsMouse ? "#4285f4" : "#4a4a4a"
                        }
                        
                        MouseArea {
                            id: cancelMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: dialog.close()
                        }
                    }
                    
                    Rectangle {
                        implicitWidth: 100
                        implicitHeight: 36
                        color: saveMouseArea.containsMouse ? "#1a73e8" : "#4285f4"
                        radius: 6
                        opacity: nameInput.text.trim() === "" ? 0.5 : 1.0
                        
                        Text {
                            anchors.centerIn: parent
                            text: isEditMode ? "Save" : "Create"
                            font.family: "Segoe UI"
                            font.pixelSize: 14
                            font.weight: Font.Medium
                            color: "#ffffff"
                        }
                        
                        MouseArea {
                            id: saveMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: nameInput.text.trim() === "" ? Qt.ArrowCursor : Qt.PointingHandCursor
                            enabled: nameInput.text.trim() !== ""
                            onClicked: dialog.save()
                        }
                    }
                }
            }
        }
    }
    
    FileDialog {
        id: imageFileDialog
        title: "Select Cover Image"
        nameFilters: ["Image files (*.png *.jpg *.jpeg)", "All files (*)"]
        onAccepted: {
            var path = selectedFile.toString()
            // Remove file:/// prefix
            path = path.replace(/^file:\/\/\//, "")
            imagePathInput.text = path
        }
    }
}
