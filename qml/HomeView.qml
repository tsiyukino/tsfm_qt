import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Rectangle {
    color: "transparent"
    
    Flickable {
        anchors.fill: parent
        contentHeight: homeContent.implicitHeight
        
        ColumnLayout {
            id: homeContent
            width: parent.width
            spacing: 60
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.topMargin: 60
            
            // Hero section
            ColumnLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 16
                
                Text {
                    text: "Welcome to File Manager"
                    font.family: "Segoe UI"
                    font.pixelSize: 48
                    font.weight: Font.Bold
                    Layout.alignment: Qt.AlignHCenter
                    color: "#4285f4"
                }
                
                Text {
                    text: "Organize and manage your files with ease"
                    font.family: "Segoe UI"
                    font.pixelSize: 20
                    color: "#666666"
                    Layout.alignment: Qt.AlignHCenter
                }
            }
            
            // Features grid
            GridLayout {
                Layout.alignment: Qt.AlignHCenter
                Layout.maximumWidth: 1000
                Layout.fillWidth: true
                Layout.leftMargin: 40
                Layout.rightMargin: 40
                columns: 3
                rowSpacing: 32
                columnSpacing: 32
                
                Repeater {
                    model: [
                        { icon: "qrc:/icons/games.svg", title: "Multi-Game Support", desc: "Manage files for multiple games in one place" },
                        { icon: "qrc:/icons/folder.svg", title: "Easy Organization", desc: "Categories, tags, and notes to keep everything organized" },
                        { icon: "qrc:/icons/settings.svg", title: "Quick Toggle", desc: "Enable or disable files with a single click" }
                    ]
                    
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 220
                        Layout.minimumWidth: 200
                        color: Qt.rgba(1, 1, 1, 0.6)
                        border.width: 1
                        border.color: Qt.rgba(0, 0, 0, 0.1)
                        radius: 16
                        
                        transform: Translate {
                            y: featureMouseArea.containsMouse ? -4 : 0
                            Behavior on y { NumberAnimation { duration: 300; easing.type: Easing.OutCubic } }
                        }
                        
                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 32
                            spacing: 16
                            
                            Image {
                                source: modelData.icon
                                Layout.preferredWidth: 64
                                Layout.preferredHeight: 64
                                Layout.alignment: Qt.AlignHCenter
                                fillMode: Image.PreserveAspectFit
                            }
                            
                            Text {
                                text: modelData.title
                                font.family: "Segoe UI"
                                font.pixelSize: 20
                                font.weight: Font.DemiBold
                                color: "#333333"
                                Layout.alignment: Qt.AlignHCenter
                                horizontalAlignment: Text.AlignHCenter
                            }
                            
                            Text {
                                text: modelData.desc
                                font.family: "Segoe UI"
                                font.pixelSize: 14
                                color: "#666666"
                                wrapMode: Text.WordWrap
                                horizontalAlignment: Text.AlignHCenter
                                Layout.fillWidth: true
                                Layout.alignment: Qt.AlignHCenter
                            }
                        }
                        
                        MouseArea {
                            id: featureMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                        }
                    }
                }
            }
            
            // Action hint
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 80
                Layout.maximumWidth: 1000
                Layout.alignment: Qt.AlignHCenter
                Layout.leftMargin: 40
                Layout.rightMargin: 40
                color: Qt.rgba(66/255, 133/255, 244/255, 0.1)
                border.width: 2
                border.color: Qt.rgba(66/255, 133/255, 244/255, 0.3)
                radius: 12
                
                Text {
                    anchors.centerIn: parent
                    text: "Select a game from the sidebar to get started"
                    font.family: "Segoe UI"
                    font.pixelSize: 16
                    color: "#4285f4"
                }
            }
            
            Item { Layout.preferredHeight: 40 }
        }
    }
}
