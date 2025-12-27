import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Dialogs

Item {
    id: root

ColumnLayout {
    anchors.fill: parent
    spacing: 0
    
    // Header
    Rectangle {
        Layout.fillWidth: true
        Layout.preferredHeight: 56
        color: "transparent"
        
        MouseArea {
            anchors.fill: parent
            z: -1
            propagateComposedEvents: true
            
            function handleClick(mouse) {
                parent.forceActiveFocus()
                mouse.accepted = false
            }
            
            onClicked: handleClick
        }
        
        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: 1
            color: Qt.rgba(0, 0, 0, 0.1)
        }
        
        Text {
            anchors.left: parent.left
            anchors.leftMargin: 16
            anchors.verticalCenter: parent.verticalCenter
            text: "Preview"
            font.family: "Segoe UI"
            font.pixelSize: 16
            font.weight: Font.DemiBold
            color: "#333333"
        }
    }
    
    // Content
    ScrollView {
        Layout.fillWidth: true
        Layout.fillHeight: true
        clip: true
        focus: true
        
        ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
        ScrollBar.vertical.policy: ScrollBar.AsNeeded
        
        // MouseArea to make preview area explicitly focusable
        MouseArea {
            anchors.fill: parent
            z: -1
            propagateComposedEvents: true
            
            function handleClick(mouse) {
                parent.forceActiveFocus()
                mouse.accepted = false
            }
            
            onClicked: handleClick
        }
        
        ColumnLayout {
            width: parent.width
            spacing: 20
            
            Item { height: 16 }
            
            // Editable name
            ColumnLayout {
                Layout.fillWidth: true
                Layout.leftMargin: 16
                Layout.rightMargin: 16
                spacing: 8
                
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8
                    visible: !nameEdit.visible
                    
                    Text {
                        text: projectManager.currentFile.name || ""
                        font.family: "Segoe UI"
                        font.pixelSize: 18
                        font.weight: Font.DemiBold
                        color: "#333333"
                        Layout.fillWidth: true
                    }
                    
                    Rectangle {
                        width: 32
                        height: 32
                        color: editNameMouseArea.containsMouse ? Qt.rgba(0, 0, 0, 0.05) : "transparent"
                        radius: 6
                        
                        Text {
                            anchors.centerIn: parent
                            text: "✎"
                            font.pixelSize: 16
                            color: "#4285f4"
                        }
                        
                        MouseArea {
                            id: editNameMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                nameEdit.text = projectManager.currentFile.name || ""
                                nameEdit.visible = true
                                nameEdit.forceActiveFocus()
                            }
                        }
                    }
                }
                
                Rectangle {
                    id: nameEdit
                    Layout.fillWidth: true
                    height: 44
                    color: Qt.rgba(255, 255, 255, 0.8)
                    border.width: nameEditInput.activeFocus ? 2 : 1
                    border.color: nameEditInput.activeFocus ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15)
                    radius: 8
                    visible: false
                    
                    TextInput {
                        id: nameEditInput
                        anchors.fill: parent
                        anchors.leftMargin: 16
                        anchors.rightMargin: 16
                        verticalAlignment: TextInput.AlignVCenter
                        font.family: "Segoe UI"
                        font.pixelSize: 14
                        color: "#333333"
                        selectByMouse: true
                        
                        Keys.onReturnPressed: {
                            if (text.trim() !== "") {
                                var fileData = { "name": text.trim() }
                                projectManager.updateFile(projectManager.currentFile.id, fileData)
                                nameEdit.visible = false
                            }
                        }
                        Keys.onEscapePressed: {
                            nameEdit.visible = false
                        }
                        onActiveFocusChanged: {
                            if (!activeFocus && text.trim() !== "") {
                                var fileData = { "name": text.trim() }
                                projectManager.updateFile(projectManager.currentFile.id, fileData)
                                nameEdit.visible = false
                            }
                        }
                    }
                }
            }
            
            // Preview image upload
            Rectangle {
                Layout.fillWidth: true
                Layout.leftMargin: 16
                Layout.rightMargin: 16
                Layout.preferredHeight: 200
                color: Qt.rgba(0, 0, 0, 0.05)
                radius: 8
                border.width: previewDropArea.containsDrag ? 2 : 0
                border.color: "#4285f4"
                
                Image {
                    anchors.fill: parent
                    source: projectManager.currentFile.preview ? "file:///" + projectManager.currentFile.preview : ""
                    fillMode: Image.PreserveAspectFit
                    visible: projectManager.currentFile.preview !== ""
                }
                
                ColumnLayout {
                    anchors.centerIn: parent
                    spacing: 12
                    visible: !projectManager.currentFile.preview || projectManager.currentFile.preview === ""
                    
                    Text {
                        text: "📷"
                        font.pixelSize: 48
                        Layout.alignment: Qt.AlignHCenter
                    }
                    
                    Text {
                        text: "Drag image here or click to upload"
                        font.family: "Segoe UI"
                        font.pixelSize: 14
                        color: "#666666"
                        Layout.alignment: Qt.AlignHCenter
                    }
                }
                
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: previewFileDialog.open()
                }
                
                DropArea {
                    id: previewDropArea
                    anchors.fill: parent
                    onDropped: {
                        if (drop.hasUrls) {
                            var url = drop.urls[0].toString()
                            var fileData = { "preview": url }
                            projectManager.updateFile(projectManager.currentFile.id, fileData)
                        }
                    }
                }
            }
            
            // Tags section
            ColumnLayout {
                Layout.fillWidth: true
                Layout.leftMargin: 16
                Layout.rightMargin: 16
                spacing: 12
                
                Text {
                    text: "Tags"
                    font.family: "Segoe UI"
                    font.pixelSize: 14
                    font.weight: Font.Medium
                    color: "#333333"
                }
                
                // Tag input
                Rectangle {
                    Layout.fillWidth: true
                    height: 36
                    color: "#ffffff"
                    border.width: tagInput.activeFocus ? 2 : 1
                    border.color: tagInput.activeFocus ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15)
                    radius: 8
                    
                    TextInput {
                        id: tagInput
                        anchors.fill: parent
                        anchors.leftMargin: 12
                        anchors.rightMargin: 12
                        verticalAlignment: TextInput.AlignVCenter
                        font.family: "Segoe UI"
                        font.pixelSize: 14
                        color: "#333333"
                        selectByMouse: true
                        
                        Text {
                            anchors.fill: parent
                            verticalAlignment: Text.AlignVCenter
                            text: "Add tag..."
                            font: parent.font
                            color: Qt.rgba(0, 0, 0, 0.4)
                            visible: parent.text === ""
                        }
                        
                        Keys.onReturnPressed: {
                            if (text.trim() !== "") {
                                var currentTags = projectManager.currentFile.tags || []
                                if (currentTags.indexOf(text.trim()) < 0) {
                                    currentTags.push(text.trim())
                                    var fileData = { "tags": currentTags }
                                    projectManager.updateFile(projectManager.currentFile.id, fileData)
                                }
                                text = ""
                            }
                        }
                    }
                }
                
                // Tag chips
                Flow {
                    Layout.fillWidth: true
                    spacing: 8
                    
                    Repeater {
                        model: projectManager.currentFile.tags || []
                        
                        Rectangle {
                            height: 32
                            width: tagChipLayout.width + 20
                            color: Qt.rgba(66/255, 133/255, 244/255, 0.1)
                            radius: 16
                            
                            RowLayout {
                                id: tagChipLayout
                                anchors.centerIn: parent
                                spacing: 8
                                
                                Text {
                                    text: modelData
                                    font.family: "Segoe UI"
                                    font.pixelSize: 13
                                    color: "#4285f4"
                                }
                                
                                Rectangle {
                                    width: 20
                                    height: 20
                                    color: removeTagMouseArea.containsMouse ? Qt.rgba(244/255, 67/255, 54/255, 0.2) : "transparent"
                                    radius: 10
                                    
                                    Text {
                                        anchors.centerIn: parent
                                        text: "×"
                                        font.pixelSize: 16
                                        color: "#666666"
                                    }
                                    
                                    MouseArea {
                                        id: removeTagMouseArea
                                        anchors.fill: parent
                                        hoverEnabled: true
                                        cursorShape: Qt.PointingHandCursor
                                        onClicked: {
                                            var currentTags = projectManager.currentFile.tags || []
                                            var newTags = currentTags.filter(t => t !== modelData)
                                            var fileData = { "tags": newTags }
                                            projectManager.updateFile(projectManager.currentFile.id, fileData)
                                        }
                                    }
                                }
                            }
                        }
                    }
                    
                    Text {
                        text: "No tags"
                        font.family: "Segoe UI"
                        font.pixelSize: 13
                        color: "#999999"
                        visible: !projectManager.currentFile.tags || projectManager.currentFile.tags.length === 0
                    }
                }
            }
            
            // Notes section
            ColumnLayout {
                Layout.fillWidth: true
                Layout.leftMargin: 16
                Layout.rightMargin: 16
                spacing: 8
                
                Text {
                    text: "Notes"
                    font.family: "Segoe UI"
                    font.pixelSize: 14
                    font.weight: Font.Medium
                    color: "#333333"
                }
                
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 120
                    color: Qt.rgba(255, 255, 255, 0.8)
                    border.width: notesInput.activeFocus ? 2 : 1
                    border.color: notesInput.activeFocus ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15)
                    radius: 8
                    
                    Flickable {
                        anchors.fill: parent
                        anchors.margins: 12
                        contentHeight: notesInput.contentHeight
                        clip: true
                        
                        TextEdit {
                            id: notesInput
                            width: parent.width
                            font.family: "Segoe UI"
                            font.pixelSize: 14
                            color: "#333333"
                            text: projectManager.currentFile.notes || ""
                            selectByMouse: true
                            wrapMode: TextEdit.Wrap
                            
                            onTextChanged: {
                                if (activeFocus) {
                                    saveNotesTimer.restart()
                                }
                            }
                            
                            Timer {
                                id: saveNotesTimer
                                interval: 500
                                onTriggered: {
                                    var fileData = { "notes": notesInput.text }
                                    projectManager.updateFile(projectManager.currentFile.id, fileData)
                                }
                            }
                        }
                        
                        Text {
                            anchors.fill: parent
                            text: "Add notes about this file..."
                            font: notesInput.font
                            color: Qt.rgba(0, 0, 0, 0.4)
                            visible: notesInput.text === ""
                        }
                    }
                }
            }
            
            Item { height: 16 }
        }
    }
    
    FileDialog {
        id: previewFileDialog
        title: "Select Preview Image"
        nameFilters: ["Image files (*.png *.jpg *.jpeg)", "All files (*)"]
        onAccepted: {
            var fileData = { "preview": selectedFile.toString() }
            projectManager.updateFile(projectManager.currentFile.id, fileData)
        }
    }
}
}
