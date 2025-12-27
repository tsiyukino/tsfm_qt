import QtQuick
import QtQuick.Layouts
import QtQuick.Effects

Rectangle {
    id: root
    
    property string iconPath
    property string labelText
    property bool isActive: false
    property bool isCollapsed: false
    
    signal clicked()
    
    height: 44
    color: isActive ? Qt.rgba(66/255, 133/255, 244/255, 0.15) : (mouseArea.containsMouse ? Qt.rgba(66/255, 133/255, 244/255, 0.1) : "transparent")
    radius: 8
    opacity: enabled ? 1.0 : 0.4
    
    Behavior on color {
        ColorAnimation { duration: 150 }
    }
    
    // Single layout that adapts - icon position animates smoothly
    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: root.isCollapsed ? 0 : 16
        anchors.rightMargin: root.isCollapsed ? 0 : 16
        spacing: root.isCollapsed ? 0 : 12
        
        Behavior on anchors.leftMargin {
            NumberAnimation { duration: 300; easing.type: Easing.InOutCubic }
        }
        Behavior on anchors.rightMargin {
            NumberAnimation { duration: 300; easing.type: Easing.InOutCubic }
        }
        Behavior on spacing {
            NumberAnimation { duration: 300; easing.type: Easing.InOutCubic }
        }
        
        Item {
            Layout.fillWidth: root.isCollapsed
            Layout.preferredWidth: root.isCollapsed ? -1 : 0
        }
        
        Image {
            id: iconImage
            Layout.preferredWidth: 20
            Layout.preferredHeight: 20
            source: iconPath
            fillMode: Image.PreserveAspectFit
            
            layer.enabled: true
            layer.effect: MultiEffect {
                brightness: 0.0
                colorization: 1.0
                colorizationColor: "#4285f4"
            }
        }
        
        Text {
            text: labelText
            font.family: "Segoe UI"
            font.pixelSize: 14
            color: isActive ? "#4285f4" : "#333333"
            Layout.fillWidth: true
            visible: !root.isCollapsed
            opacity: root.isCollapsed ? 0 : 1
            
            Behavior on opacity {
                NumberAnimation { duration: 200 }
            }
        }
        
        Item {
            Layout.fillWidth: root.isCollapsed
            Layout.preferredWidth: root.isCollapsed ? -1 : 0
        }
    }
    
    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
