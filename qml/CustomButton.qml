import QtQuick
import QtQuick.Layouts
import QtQuick.Effects

Rectangle {
    id: button
    
    property string text: ""
    property string iconSource: ""
    property int iconSize: 18
    property bool isEnabled: true
    
    signal clicked()
    
    implicitWidth: contentRow.width + 32
    implicitHeight: 36
    
    color: !isEnabled ? Qt.rgba(1, 1, 1, 0.5) : 
           (mouseArea.containsMouse ? "#ffffff" : Qt.rgba(1, 1, 1, 0.8))
    border.width: 1
    border.color: !isEnabled ? Qt.rgba(0, 0, 0, 0.1) :
                  (mouseArea.containsMouse ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15))
    radius: 6
    
    opacity: isEnabled ? 1.0 : 0.5
    
    // Hover lift effect
    transform: Translate {
        y: mouseArea.containsMouse && isEnabled ? -1 : 0
        Behavior on y { NumberAnimation { duration: 150 } }
    }
    
    Behavior on color { ColorAnimation { duration: 200 } }
    Behavior on border.color { ColorAnimation { duration: 200 } }
    
    RowLayout {
        id: contentRow
        anchors.centerIn: parent
        spacing: 6
        
        Image {
            id: iconImage
            Layout.preferredWidth: iconSize
            Layout.preferredHeight: iconSize
            source: iconSource
            visible: iconSource !== ""
            fillMode: Image.PreserveAspectFit
            
            layer.enabled: true
            layer.effect: MultiEffect {
                brightness: 0.0
                colorization: 1.0
                colorizationColor: mouseArea.containsMouse && isEnabled ? "#4285f4" : "#4a4a4a"
            }
        }
        
        Text {
            text: button.text
            font.family: "Segoe UI"
            font.pixelSize: 14
            font.weight: Font.Medium
            color: mouseArea.containsMouse && isEnabled ? "#4285f4" : "#4a4a4a"
            visible: button.text !== ""
            
            Behavior on color { ColorAnimation { duration: 200 } }
        }
    }
    
    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: isEnabled ? Qt.PointingHandCursor : Qt.ArrowCursor
        onClicked: if (isEnabled) button.clicked()
    }
}
