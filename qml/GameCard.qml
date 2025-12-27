import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Effects

Rectangle {
    id: root
    
    property string gameName: ""
    property string gameImage: ""
    property int projectCount: 0
    property int gameId: -1
    
    signal clicked()
    signal editClicked()
    signal deleteClicked()
    
    color: "#ffffff"
    radius: 16
    border.width: 1
    border.color: Qt.rgba(0, 0, 0, 0.1)
    clip: true
    
    property bool isHovered: false
    
    // Shadow effect
    layer.enabled: true
    layer.effect: MultiEffect {
        shadowEnabled: true
        shadowBlur: isHovered ? 0.8 : 0.4
        shadowOpacity: isHovered ? 0.15 : 0.1
        shadowVerticalOffset: isHovered ? 8 : 4
        shadowHorizontalOffset: 0
    }
    
    // Hover lift effect
    transform: Translate {
        y: isHovered ? -4 : 0
        Behavior on y {
            NumberAnimation { duration: 300; easing.type: Easing.OutCubic }
        }
    }
    
    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        
        // Image/Icon area - takes 2/3 of card height
        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: root.height * 0.66
            
            // Background and image container
            Rectangle {
                anchors.fill: parent
                color: Qt.rgba(66/255, 133/255, 244/255, 0.05)
                
                // Image - simple clipping with parent's clip: true
                Image {
                    id: previewImage
                    anchors.fill: parent
                    source: gameImage
                    fillMode: Image.PreserveAspectCrop
                    visible: gameImage !== ""
                    cache: false
                    asynchronous: true
                }
                
                // Icon when no image
                Image {
                    anchors.centerIn: parent
                    width: 80
                    height: 80
                    source: "qrc:/icons/games.svg"
                    fillMode: Image.PreserveAspectFit
                    visible: gameImage === ""
                    
                    layer.enabled: true
                    layer.effect: MultiEffect {
                        brightness: 0.0
                        colorization: 1.0
                        colorizationColor: "#4285f4"
                    }
                }
            }
            
            // Gradient fade to white at bottom
            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: 80
                gradient: Gradient {
                    GradientStop { position: 0.0; color: "transparent" }
                    GradientStop { position: 1.0; color: "#ffffff" }
                }
            }
            
            // MouseArea for image area
            MouseArea {
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: root.clicked()
                onEntered: root.isHovered = true
                onExited: {
                    if (!editMouseArea.containsMouse && !deleteMouseArea.containsMouse) {
                        root.isHovered = false
                    }
                }
            }
        }
        
        // Info area - takes 1/3 of card height
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
            
            // Text content
            ColumnLayout {
                anchors.fill: parent
                anchors.leftMargin: 16
                anchors.rightMargin: 16
                anchors.topMargin: 8
                anchors.bottomMargin: 16
                spacing: 4
                
                Text {
                    text: gameName
                    font.family: "Segoe UI"
                    font.pixelSize: 18
                    font.weight: Font.DemiBold
                    color: "#333333"
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
                
                Text {
                    text: projectCount === 0 ? "No projects" : 
                          projectCount === 1 ? "1 project" : 
                          projectCount + " projects"
                    font.family: "Segoe UI"
                    font.pixelSize: 14
                    color: "#666666"
                    Layout.fillWidth: true
                }
                
                Item { Layout.fillHeight: true }
            }
            
            // MouseArea for text area - BEHIND buttons
            MouseArea {
                anchors.fill: parent
                anchors.rightMargin: 80  // Don't cover buttons area
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: root.clicked()
                onEntered: root.isHovered = true
                onExited: {
                    if (!editMouseArea.containsMouse && !deleteMouseArea.containsMouse) {
                        root.isHovered = false
                    }
                }
            }
            
            // Edit/Delete buttons - bottom right corner - ON TOP
            RowLayout {
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                anchors.margins: 8
                spacing: 4
                opacity: root.isHovered ? 1.0 : 0.0
                z: 100  // Ensure buttons are on top
                
                Behavior on opacity {
                    NumberAnimation { duration: 200 }
                }
                
                Rectangle {
                    width: 32
                    height: 32
                    color: editMouseArea.containsMouse ? Qt.rgba(66/255, 133/255, 244/255, 0.2) : Qt.rgba(255, 255, 255, 0.95)
                    radius: 6
                    border.width: 1
                    border.color: Qt.rgba(0, 0, 0, 0.1)
                    
                    Text {
                        anchors.centerIn: parent
                        text: "✎"
                        font.pixelSize: 16
                        color: "#4285f4"
                    }
                    
                    MouseArea {
                        id: editMouseArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            root.editClicked()
                        }
                        onEntered: root.isHovered = true
                        onExited: root.isHovered = false
                    }
                }
                
                Rectangle {
                    width: 32
                    height: 32
                    color: deleteMouseArea.containsMouse ? Qt.rgba(244/255, 67/255, 54/255, 0.2) : Qt.rgba(255, 255, 255, 0.95)
                    radius: 6
                    border.width: 1
                    border.color: Qt.rgba(0, 0, 0, 0.1)
                    
                    Text {
                        anchors.centerIn: parent
                        text: "×"
                        font.pixelSize: 20
                        color: "#f44336"
                    }
                    
                    MouseArea {
                        id: deleteMouseArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            root.deleteClicked()
                        }
                        onEntered: root.isHovered = true
                        onExited: root.isHovered = false
                    }
                }
            }
        }
    }
}
