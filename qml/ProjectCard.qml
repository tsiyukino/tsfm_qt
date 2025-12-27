import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    required property var projectData
    
    width: 260
    height: 320
    color: "#ffffff"
    radius: 12
    border.width: 1
    border.color: cardMouse.containsMouse ? "#1a73e8" : "#e8eaed"
    
    layer.enabled: true
    layer.effect: ShaderEffect {
        property real shadowOpacity: cardMouse.containsMouse ? 0.15 : 0.08
    }
    
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 16
        
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 160
            color: "#f1f3f4"
            radius: 8
            
            Text {
                anchors.centerIn: parent
                text: projectData.name ? projectData.name.substring(0, 2).toUpperCase() : "PR"
                font.family: "Google Sans"
                font.pixelSize: 56
                font.weight: Font.Medium
                color: "#1a73e8"
            }
        }
        
        Text {
            text: projectData.name || "Unnamed Project"
            font.family: "Google Sans"
            font.pixelSize: 20
            font.weight: Font.Normal
            color: "#202124"
            Layout.fillWidth: true
            elide: Text.ElideRight
        }
        
        Text {
            text: projectData.description || "No description"
            font.family: "Roboto"
            font.pixelSize: 14
            color: "#5f6368"
            Layout.fillWidth: true
            Layout.fillHeight: true
            wrapMode: Text.WordWrap
            elide: Text.ElideRight
            maximumLineCount: 2
        }
        
        Button {
            text: "Open"
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            font.family: "Roboto"
            font.pixelSize: 14
            font.weight: Font.Medium
            
            background: Rectangle {
                color: parent.hovered ? "#e8f0fe" : "transparent"
                border.width: 1
                border.color: "#1a73e8"
                radius: 20
            }
            
            contentItem: Text {
                text: parent.text
                font: parent.font
                color: "#1a73e8"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
            
            onClicked: {
                projectManager.loadProject(projectData.id)
                var sidebar = parent.parent.parent.parent.parent.parent.children[0].children[0]
                sidebar.currentIndex = 2
            }
        }
    }
    
    MouseArea {
        id: cardMouse
        anchors.fill: parent
        cursorShape: Qt.PointingHandCursor
        hoverEnabled: true
        onClicked: {
            projectManager.loadProject(projectData.id)
            var sidebar = parent.parent.parent.parent.parent.children[0].children[0]
            sidebar.currentIndex = 2
        }
    }
}
