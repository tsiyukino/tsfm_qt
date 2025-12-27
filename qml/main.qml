import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Window

Window {
    id: root
    width: 1280
    height: 800
    minimumWidth: 900
    minimumHeight: 600
    visible: true
    title: "File Manager"
    
    // Background gradient - Google Blue gradient
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#4285f4" }
            GradientStop { position: 1.0; color: "#1a73e8" }
        }
    }
    
    RowLayout {
        anchors.fill: parent
        spacing: 0
        
        Sidebar {
            id: sidebar
            Layout.fillHeight: true
            Layout.preferredWidth: width
        }
        
        // Main content area
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: Qt.rgba(1, 1, 1, 0.9)
            
            StackLayout {
                id: stackLayout
                anchors.fill: parent
                currentIndex: sidebar.currentIndex
                
                HomeView {}
                ProjectsView {}
                ManagerView {}
                TagsView {}
                SettingsView {}
            }
        }
    }
}
