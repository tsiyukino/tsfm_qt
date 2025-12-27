import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Rectangle {
    color: "transparent"
    
    Component.onCompleted: {
        projectManager.loadProjects()
    }
    
    Connections {
        target: projectManager
        function onProjectsChanged() {
            console.log("Projects changed, count:", projectManager.projects.length)
        }
        function onErrorOccurred(message) {
            console.log("ProjectManager error:", message)
        }
    }
    
    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        
        // Header
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 80
            color: "transparent"
            
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 32
                anchors.rightMargin: 32
                spacing: 16
                
                Text {
                    text: "Games"
                    font.family: "Segoe UI"
                    font.pixelSize: 32
                    font.weight: Font.Bold
                    color: "#333333"
                    Layout.fillWidth: true
                }
                
                CustomButton {
                    text: "Add Game"
                    iconSource: "qrc:/icons/games.svg"
                    onClicked: addGameDialog.open()
                }
            }
        }
        
        // Games grid - SCROLLABLE, CENTER ALIGNED, WRAPPING
        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            contentWidth: availableWidth
            
            ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
            ScrollBar.vertical.policy: ScrollBar.AsNeeded
            
            Flickable {
                anchors.fill: parent
                contentWidth: parent.width
                contentHeight: gamesFlow.implicitHeight + 64
                
                Flow {
                    id: gamesFlow
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: Math.min(parent.width - 64, 1400)
                    y: 32
                    spacing: 32
                    
                    Repeater {
                        model: projectManager.projects
                        
                        delegate: GameCard {
                            width: 220
                            height: 293
                            
                            gameName: modelData.name || ""
                            gameImage: modelData.image_path || modelData.preview || ""
                            projectCount: 0
                            gameId: modelData.id
                            
                            Component.onCompleted: {
                                console.log("Card created - Name:", modelData.name, "ID:", modelData.id)
                            }
                            
                            onClicked: {
                                console.log("Card clicked - Setting current project to:", modelData.id)
                                projectManager.currentProjectId = modelData.id
                                sidebar.currentIndex = 2
                            }
                            
                            onEditClicked: {
                                console.log("Edit clicked for:", modelData.name, "ID:", modelData.id, "type:", typeof modelData.id)
                                // Set properties directly
                                editGameDialog.gameId = modelData.id
                                editGameDialog.gameName = modelData.name || ""
                                editGameDialog.gameImagePath = modelData.image_path || modelData.preview || ""
                                editGameDialog.gameDescription = modelData.description || ""
                                // Verify they were set
                                console.log("After setting - dialog.gameId:", editGameDialog.gameId, "type:", typeof editGameDialog.gameId)
                                editGameDialog.open()
                            }
                            
                            onDeleteClicked: {
                                console.log("Delete clicked for:", modelData.name, "ID:", modelData.id)
                                deleteDialog.gameId = modelData.id
                                deleteDialog.gameName = modelData.name || ""
                                deleteDialog.open()
                            }
                        }
                    }
                }
            }
        }
    }
    
    // Add Game Dialog
    GameDialog {
        id: addGameDialog
        title: "Add New Game"
        isEditMode: false
    }
    
    // Edit Game Dialog
    GameDialog {
        id: editGameDialog
        title: "Edit Game"
        isEditMode: true
    }
    
    // Delete Confirmation Dialog
    Rectangle {
        id: deleteDialog
        anchors.fill: parent
        color: Qt.rgba(0, 0, 0, 0.5)
        visible: false
        z: 1000
        
        property var gameId: -1
        property string gameName: ""
        
        function open() {
            visible = true
            console.log("Delete dialog opened - Game ID:", gameId, "(type:", typeof gameId, ") Name:", gameName)
        }
        
        function close() {
            visible = false
        }
        
        // Background - close on click
        MouseArea {
            anchors.fill: parent
            onClicked: deleteDialog.close()
        }
        
        // Dialog box
        Rectangle {
            anchors.centerIn: parent
            width: 400
            height: 200
            color: "#ffffff"
            radius: 12
            
            // Prevent closing when clicking inside dialog
            MouseArea {
                anchors.fill: parent
                onClicked: {} // Block click propagation
            }
            
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 20
                
                Text {
                    text: "Delete Game"
                    font.family: "Segoe UI"
                    font.pixelSize: 20
                    font.weight: Font.Bold
                    color: "#333333"
                }
                
                Text {
                    text: "Are you sure you want to delete \"" + deleteDialog.gameName + "\"?\nThis action cannot be undone."
                    font.family: "Segoe UI"
                    font.pixelSize: 14
                    color: "#666666"
                    wrapMode: Text.WordWrap
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                }
                
                RowLayout {
                    Layout.alignment: Qt.AlignRight
                    spacing: 12
                    
                    Rectangle {
                        implicitWidth: 80
                        implicitHeight: 36
                        color: cancelDeleteMouseArea.containsMouse ? "#ffffff" : Qt.rgba(1, 1, 1, 0.8)
                        border.width: 1
                        border.color: cancelDeleteMouseArea.containsMouse ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15)
                        radius: 6
                        
                        Text {
                            anchors.centerIn: parent
                            text: "Cancel"
                            font.family: "Segoe UI"
                            font.pixelSize: 14
                            font.weight: Font.Medium
                            color: cancelDeleteMouseArea.containsMouse ? "#4285f4" : "#4a4a4a"
                        }
                        
                        MouseArea {
                            id: cancelDeleteMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: deleteDialog.close()
                        }
                    }
                    
                    Rectangle {
                        implicitWidth: 100
                        implicitHeight: 36
                        color: confirmDeleteMouseArea.containsMouse ? "#d32f2f" : "#f44336"
                        radius: 6
                        
                        Text {
                            anchors.centerIn: parent
                            text: "Delete"
                            font.family: "Segoe UI"
                            font.pixelSize: 14
                            font.weight: Font.Medium
                            color: "#ffffff"
                        }
                        
                        MouseArea {
                            id: confirmDeleteMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                console.log("Delete confirmed - Calling deleteProject with ID:", deleteDialog.gameId, "(type:", typeof deleteDialog.gameId, ")")
                                projectManager.deleteProject(deleteDialog.gameId)
                                deleteDialog.close()
                            }
                        }
                    }
                }
            }
        }
    }
}
