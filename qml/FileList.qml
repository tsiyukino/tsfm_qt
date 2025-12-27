import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Effects

Item {
    id: root
    
    property var selectedModIds: []
    property string searchQuery: ""
    property string viewMode: "list"  // "list" or "cards"
    
    Rectangle {
        id: fileListBackground
        anchors.fill: parent
        color: "transparent"
    
    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        
        // Search bar with select all and view toggle
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 50
            color: "#f8f9fa"
            
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 16
                anchors.rightMargin: 16
                spacing: 12
                
                // Select all checkbox
                Rectangle {
                    width: 20
                    height: 20
                    color: allSelectedCheckbox ? "#4285f4" : "transparent"
                    border.width: 2
                    border.color: allSelectedCheckbox ? "#4285f4" : Qt.rgba(0, 0, 0, 0.3)
                    radius: 4
                    
                    property bool allSelectedCheckbox: {
                        if (visibleFileIds.length === 0) return false
                        return visibleFileIds.every(id => root.selectedModIds.indexOf(id) >= 0)
                    }
                    
                    property var visibleFileIds: {
                        var ids = []
                        for (var i = 0; i < projectManager.files.length; i++) {
                            var file = projectManager.files[i]
                            if (searchQuery === "" || 
                                file.name.toLowerCase().indexOf(searchQuery.toLowerCase()) >= 0 ||
                                (file.tags && file.tags.some(tag => tag.toLowerCase().indexOf(searchQuery.toLowerCase()) >= 0))) {
                                ids.push(file.id)
                            }
                        }
                        return ids
                    }
                    
                    Text {
                        anchors.centerIn: parent
                        text: "✓"
                        font.pixelSize: 14
                        font.weight: Font.Bold
                        color: "#ffffff"
                        visible: parent.allSelectedCheckbox
                    }
                    
                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            if (parent.allSelectedCheckbox) {
                                root.selectedModIds = []
                            } else {
                                root.selectedModIds = parent.visibleFileIds
                            }
                        }
                    }
                }
                
                // Search input
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 36
                    color: "#ffffff"
                    border.width: 1
                    border.color: Qt.rgba(0, 0, 0, 0.15)
                    radius: 18
                    
                    TextInput {
                        id: searchInput
                        anchors.fill: parent
                        anchors.leftMargin: 16
                        anchors.rightMargin: clearButton.visible ? 36 : 16
                        verticalAlignment: TextInput.AlignVCenter
                        font.family: "Segoe UI"
                        font.pixelSize: 14
                        color: "#333333"
                        text: root.searchQuery
                        selectByMouse: true
                        clip: true
                        
                        onTextChanged: root.searchQuery = text
                        
                        Text {
                            anchors.fill: parent
                            verticalAlignment: Text.AlignVCenter
                            text: "Search by name or tag..."
                            font.family: "Segoe UI"
                            font.pixelSize: 14
                            color: Qt.rgba(0, 0, 0, 0.4)
                            visible: searchInput.text === "" && !searchInput.activeFocus
                        }
                    }
                    
                    // Clear button
                    Rectangle {
                        id: clearButton
                        anchors.right: parent.right
                        anchors.rightMargin: 8
                        anchors.verticalCenter: parent.verticalCenter
                        width: 24
                        height: 24
                        color: clearMouseArea.containsMouse ? Qt.rgba(0, 0, 0, 0.1) : "transparent"
                        radius: 12
                        visible: searchInput.text !== ""
                        
                        Text {
                            anchors.centerIn: parent
                            text: "×"
                            font.pixelSize: 18
                            color: "#666666"
                        }
                        
                        MouseArea {
                            id: clearMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                root.searchQuery = ""
                                searchInput.text = ""
                            }
                        }
                    }
                }
                
                // View mode segment control
                Rectangle {
                    width: 80
                    height: 32
                    color: "#ffffff"
                    border.width: 1
                    border.color: Qt.rgba(0, 0, 0, 0.15)
                    radius: 16
                    
                    RowLayout {
                        anchors.fill: parent
                        spacing: 0
                        
                        // List view button
                        Rectangle {
                            Layout.fillHeight: true
                            Layout.preferredWidth: 40
                            color: root.viewMode === "list" ? "#4285f4" : "transparent"
                            radius: 16
                            
                            Image {
                                anchors.centerIn: parent
                                width: 18
                                height: 18
                                source: "qrc:/icons/list.svg"
                                fillMode: Image.PreserveAspectFit
                                
                                layer.enabled: true
                                layer.effect: MultiEffect {
                                    brightness: 0.0
                                    colorization: 1.0
                                    colorizationColor: root.viewMode === "list" ? "#ffffff" : "#666666"
                                }
                            }
                            
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: root.viewMode = "list"
                            }
                        }
                        
                        // Cards view button
                        Rectangle {
                            Layout.fillHeight: true
                            Layout.preferredWidth: 40
                            color: root.viewMode === "cards" ? "#4285f4" : "transparent"
                            radius: 16
                            
                            Image {
                                anchors.centerIn: parent
                                width: 18
                                height: 18
                                source: "qrc:/icons/cards_view.svg"
                                fillMode: Image.PreserveAspectFit
                                
                                layer.enabled: true
                                layer.effect: MultiEffect {
                                    brightness: 0.0
                                    colorization: 1.0
                                    colorizationColor: root.viewMode === "cards" ? "#ffffff" : "#666666"
                                }
                            }
                            
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: root.viewMode = "cards"
                            }
                        }
                    }
                }
            }
        }
        
        // File list
        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            focus: true
            
            ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
            ScrollBar.vertical.policy: ScrollBar.AsNeeded
            
            // MouseArea to make file list area explicitly focusable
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
            
            ListView {
                id: fileListView
                anchors.fill: parent
                anchors.margins: 16
                spacing: 8
                
                // MouseArea to catch focus when clicking in file list area
                MouseArea {
                    anchors.fill: parent
                    z: -1
                    propagateComposedEvents: true
                    
                    function handleClick(mouse) {
                        fileListView.forceActiveFocus()
                        mouse.accepted = false
                    }
                    
                    onClicked: handleClick
                }
                
                model: {
                    var filtered = []
                    for (var i = 0; i < projectManager.files.length; i++) {
                        var file = projectManager.files[i]
                        if (searchQuery === "" || 
                            file.name.toLowerCase().indexOf(searchQuery.toLowerCase()) >= 0 ||
                            (file.tags && file.tags.some(tag => tag.toLowerCase().indexOf(searchQuery.toLowerCase()) >= 0))) {
                            filtered.push(file)
                        }
                    }
                    return filtered
                }
                
                delegate: FileItem {
                    width: fileListView.width
                    fileData: modelData
                    isSelected: projectManager.currentFile.id === modelData.id
                    isMultiSelected: root.selectedModIds.indexOf(modelData.id) >= 0
                    
                    onClicked: {
                        // Toggle: if already selected, deselect to hide preview
                        if (projectManager.currentFile.id === modelData.id) {
                            projectManager.selectFile(-1)
                        } else {
                            projectManager.selectFile(modelData.id)
                        }
                        root.selectedModIds = []
                    }
                    
                    onMultiSelectToggled: {
                        var index = root.selectedModIds.indexOf(modelData.id)
                        var newSelection = root.selectedModIds.slice()
                        if (index >= 0) {
                            newSelection.splice(index, 1)
                        } else {
                            newSelection.push(modelData.id)
                        }
                        root.selectedModIds = newSelection
                    }
                }
                
                // Empty state
                Item {
                    anchors.fill: parent
                    visible: fileListView.count === 0
                    
                    Text {
                        anchors.centerIn: parent
                        text: searchQuery !== "" ? "No files match your search." : "No files in this category."
                        font.family: "Segoe UI"
                        font.pixelSize: 14
                        color: "#999999"
                    }
                }
            }
        }
    }
    }
}
