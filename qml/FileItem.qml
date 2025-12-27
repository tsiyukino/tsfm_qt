import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Effects

Rectangle {
    id: root
    height: 70
    color: "#ffffff"
    border.width: isSelected ? 2 : 1
    border.color: isSelected ? "#4285f4" : isMultiSelected ? "#e8f0fe" : Qt.rgba(0, 0, 0, 0.1)
    radius: 8
    
    property var fileData
    property bool isSelected: false
    property bool isMultiSelected: false
    
    signal clicked()
    signal multiSelectToggled()
    
    layer.enabled: fileMouseArea.containsMouse
    layer.effect: MultiEffect {
        shadowEnabled: true
        shadowBlur: 0.3
        shadowOpacity: 0.1
        shadowVerticalOffset: 2
        shadowHorizontalOffset: 0
    }
    
    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 16
        anchors.rightMargin: 16
        spacing: 12
        
        // Multi-select checkbox
        Rectangle {
            width: 20
            height: 20
            color: root.isMultiSelected ? "#4285f4" : "transparent"
            border.width: 2
            border.color: root.isMultiSelected ? "#4285f4" : Qt.rgba(0, 0, 0, 0.3)
            radius: 4
            
            Text {
                anchors.centerIn: parent
                text: "✓"
                font.pixelSize: 14
                font.weight: Font.Bold
                color: "#ffffff"
                visible: root.isMultiSelected
            }
            
            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: {
                    mouse.accepted = true
                    root.multiSelectToggled()
                }
            }
        }
        
        // File info
        ColumnLayout {
            Layout.fillWidth: true
            spacing: 4
            
            Text {
                text: fileData.name || ""
                font.family: "Segoe UI"
                font.pixelSize: 14
                font.weight: Font.Medium
                color: "#333333"
                Layout.fillWidth: true
                elide: Text.ElideRight
            }
            
            // Tags
            Flow {
                Layout.fillWidth: true
                spacing: 4
                visible: fileData.tags && fileData.tags.length > 0
                
                Repeater {
                    model: fileData.tags || []
                    
                    Rectangle {
                        height: 20
                        width: tagText.width + 12
                        color: Qt.rgba(66/255, 133/255, 244/255, 0.1)
                        radius: 10
                        
                        Text {
                            id: tagText
                            anchors.centerIn: parent
                            text: modelData
                            font.family: "Segoe UI"
                            font.pixelSize: 11
                            color: "#4285f4"
                        }
                    }
                }
            }
        }
        
        // Status badge
        Rectangle {
            implicitWidth: 80
            implicitHeight: 24
            color: fileData.enabled ? Qt.rgba(76/255, 175/255, 80/255, 0.1) : Qt.rgba(244/255, 67/255, 54/255, 0.1)
            radius: 12
            
            Text {
                anchors.centerIn: parent
                text: fileData.enabled ? "Enabled" : "Disabled"
                font.family: "Segoe UI"
                font.pixelSize: 12
                font.weight: Font.Medium
                color: fileData.enabled ? "#4caf50" : "#f44336"
            }
        }
    }
    
    MouseArea {
        id: fileMouseArea
        anchors.fill: parent
        anchors.leftMargin: 40  // Don't cover checkbox
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
