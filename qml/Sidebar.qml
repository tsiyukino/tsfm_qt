import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Effects

Rectangle {
    id: sidebar
    width: collapsed ? 60 : 240
    color: "#ffffff"
    
    property int currentIndex: 0
    property bool projectSelected: projectManager.currentProjectId >= 0
    property bool collapsed: true
    
    Behavior on width {
        NumberAnimation { duration: 300; easing.type: Easing.InOutCubic }
    }
    
    // Right border
    Rectangle {
        anchors.right: parent.right
        width: 1
        height: parent.height
        color: Qt.rgba(0, 0, 0, 0.1)
    }
    
    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        
        // Header
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 60
            color: "transparent"
            
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 16
                anchors.rightMargin: 16
                spacing: 0
                
                Text {
                    text: "File Manager"
                    font.family: "Segoe UI"
                    font.pixelSize: 20
                    font.weight: Font.Bold
                    visible: !sidebar.collapsed
                    opacity: sidebar.collapsed ? 0 : 1
                    Layout.fillWidth: true
                    color: "#4285f4"
                    
                    Behavior on opacity {
                        NumberAnimation { duration: 200 }
                    }
                }
                
                Item { Layout.fillWidth: true }
                
                Rectangle {
                    Layout.preferredWidth: 28
                    Layout.preferredHeight: 28
                    color: collapseMouseArea.containsMouse ? Qt.rgba(66/255, 133/255, 244/255, 0.1) : "transparent"
                    radius: 4
                    
                    Image {
                        anchors.centerIn: parent
                        width: 20
                        height: 20
                        source: sidebar.collapsed ? "qrc:/icons/menu.svg" : "qrc:/icons/close.svg"
                        fillMode: Image.PreserveAspectFit
                        
                        layer.enabled: true
                        layer.effect: MultiEffect {
                            brightness: 0.0
                            colorization: 1.0
                            colorizationColor: "#4285f4"
                        }
                    }
                    
                    MouseArea {
                        id: collapseMouseArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: sidebar.collapsed = !sidebar.collapsed
                    }
                }
            }
        }
        
        // Navigation items
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
            
            ColumnLayout {
                anchors.fill: parent
                anchors.topMargin: 12
                anchors.leftMargin: 8
                anchors.rightMargin: 8
                spacing: 4
                
                NavButton {
                    Layout.fillWidth: true
                    iconPath: "qrc:/icons/home.svg"
                    labelText: "Home"
                    isActive: sidebar.currentIndex === 0
                    isCollapsed: sidebar.collapsed
                    onClicked: sidebar.currentIndex = 0
                }
                
                NavButton {
                    Layout.fillWidth: true
                    iconPath: "qrc:/icons/games.svg"
                    labelText: "Games"
                    isActive: sidebar.currentIndex === 1
                    isCollapsed: sidebar.collapsed
                    onClicked: sidebar.currentIndex = 1
                }
                
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 1
                    Layout.leftMargin: sidebar.collapsed ? 0 : 8
                    Layout.rightMargin: sidebar.collapsed ? 0 : 8
                    Layout.topMargin: 8
                    Layout.bottomMargin: 8
                    color: Qt.rgba(0, 0, 0, 0.1)
                }
                
                NavButton {
                    Layout.fillWidth: true
                    iconPath: "qrc:/icons/folder.svg"
                    labelText: "File Manager"
                    isActive: sidebar.currentIndex === 2
                    isCollapsed: sidebar.collapsed
                    enabled: sidebar.projectSelected
                    onClicked: if (enabled) sidebar.currentIndex = 2
                }
                
                NavButton {
                    Layout.fillWidth: true
                    iconPath: "qrc:/icons/tags.svg"
                    labelText: "Tags"
                    isActive: sidebar.currentIndex === 3
                    isCollapsed: sidebar.collapsed
                    enabled: sidebar.projectSelected
                    onClicked: if (enabled) sidebar.currentIndex = 3
                }
                
                Item { Layout.fillHeight: true }
            }
        }
        
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 1
            color: Qt.rgba(0, 0, 0, 0.1)
        }
        
        // Settings button at bottom
        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: 60
            
            NavButton {
                anchors.top: parent.top
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.leftMargin: 8
                anchors.rightMargin: 8
                anchors.topMargin: 8
                height: 44
                iconPath: "qrc:/icons/settings.svg"
                labelText: "Settings"
                isActive: sidebar.currentIndex === 4
                isCollapsed: sidebar.collapsed
                onClicked: sidebar.currentIndex = 4
            }
        }
    }
}
