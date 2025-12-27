import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Effects

ScrollView {
    id: root
    clip: true
    focus: true
    
    ScrollBar.horizontal.policy: ScrollBar.AlwaysOff
    ScrollBar.vertical.policy: ScrollBar.AsNeeded
    
    // MouseArea to make this area explicitly focusable
    MouseArea {
        anchors.fill: parent
        z: -1
        propagateComposedEvents: true
        
        function handleClick(mouse) {
            root.forceActiveFocus()
            mouse.accepted = false
        }
        
        onClicked: handleClick
    }
    
    ListView {
        id: categoryList
        anchors.fill: parent
        model: projectManager.categories
        spacing: 2
        
        // MouseArea to catch focus when clicking in category area
        MouseArea {
            anchors.fill: parent
            z: -1
            propagateComposedEvents: true
            
            function handleClick(mouse) {
                categoryList.forceActiveFocus()
                mouse.accepted = false
            }
            
            onClicked: handleClick
        }
        
        delegate: Rectangle {
            width: categoryList.width
            height: 36
            color: modelData.id === projectManager.currentCategoryId ? Qt.rgba(66/255, 133/255, 244/255, 0.1) : 
                   categoryMouseArea.containsMouse ? Qt.rgba(0, 0, 0, 0.05) : "transparent"
            
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 8 + (modelData.depth * 20)
                anchors.rightMargin: 8
                spacing: 4
                
                // Expand/collapse button
                Item {
                    width: 20
                    height: 20
                    visible: modelData.hasChildren
                    
                    Image {
                        anchors.centerIn: parent
                        width: 12
                        height: 12
                        source: modelData.expanded ? "qrc:/icons/fold.svg" : "qrc:/icons/unfold.svg"
                        fillMode: Image.PreserveAspectFit
                        
                        layer.enabled: true
                        layer.effect: MultiEffect {
                            brightness: 0.0
                            colorization: 1.0
                            colorizationColor: "#666666"
                        }
                    }
                    
                    MouseArea {
                        id: collapseButtonArea
                        anchors.fill: parent
                        anchors.margins: -2  // Extend clickable area slightly
                        cursorShape: Qt.PointingHandCursor
                        z: 1000
                        onClicked: {
                            console.log("Collapse button clicked for category:", modelData.name, "id:", modelData.id, "current expanded:", modelData.expanded)
                            projectManager.toggleCategory(modelData.id)
                            mouse.accepted = true
                        }
                    }
                }
                
                // Spacer when no children
                Item {
                    width: 20
                    height: 20
                    visible: !modelData.hasChildren
                }
                
                // Folder icon
                Image {
                    width: 18
                    height: 18
                    source: "qrc:/icons/folder.svg"
                    fillMode: Image.PreserveAspectFit
                    
                    layer.enabled: true
                    layer.effect: MultiEffect {
                        brightness: 0.0
                        colorization: 1.0
                        colorizationColor: modelData.id === projectManager.currentCategoryId ? "#4285f4" : "#666666"
                    }
                }
                
                // Category name - LEFT ALIGNED
                Text {
                    text: modelData.name || ""
                    font.family: "Segoe UI"
                    font.pixelSize: 13
                    color: modelData.id === projectManager.currentCategoryId ? "#4285f4" : "#333333"
                    Layout.fillWidth: true
                    elide: Text.ElideRight
                }
            }
            
            MouseArea {
                id: categoryMouseArea
                anchors.fill: parent
                anchors.leftMargin: 28 + (modelData.depth * 20)  // Account for indentation!
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: {
                    projectManager.currentCategoryId = modelData.id
                    projectManager.loadFiles(modelData.id)
                }
            }
        }
    }
}
