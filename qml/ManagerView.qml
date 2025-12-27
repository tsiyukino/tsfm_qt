import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Effects

Rectangle {
    id: root
    color: "transparent"
    
    property var selectedModIds: []
    property string searchQuery: ""
    property bool categoryPanelExpanded: false  // Collapsed by default
    
    // FOCUS SINK - invisible item that accepts focus to clear TextInput
    Item {
        id: focusSink
        focus: true
        visible: false
    }
    
    Component.onCompleted: {
        if (projectManager.currentProjectId > 0) {
            projectManager.loadCategories()
        }
    }
    
    // GLOBAL MouseArea - catches ALL clicks and moves focus to sink
    MouseArea {
        anchors.fill: parent
        z: -1000  // Far behind everything
        propagateComposedEvents: true
        onPressed: (mouse) => {
            focusSink.forceActiveFocus()  // Move focus to invisible sink
            mouse.accepted = false
        }
    }
    
    RowLayout {
        anchors.fill: parent
        spacing: 0
        
        // Left Panel - Categories Tree (collapsible)
        Item {
            Layout.fillHeight: true
            Layout.preferredWidth: categoryPanelExpanded ? 240 : 0
            clip: true
            
            Behavior on Layout.preferredWidth {
                NumberAnimation { duration: 250; easing.type: Easing.InOutQuad }
            }
            
            Rectangle {
                anchors.fill: parent
                color: "#ffffff"
                border.width: 1
                border.color: Qt.rgba(0, 0, 0, 0.1)
                
                ColumnLayout {
                    anchors.fill: parent
                    spacing: 0
                    
                    // Header
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 56
                        color: "transparent"
                        
                        MouseArea {
                            anchors.fill: parent
                            z: -1
                            propagateComposedEvents: true
                            onClicked: (mouse) => {

                                focus = true

                                parent.forceActiveFocus()
                                mouse.accepted = false

                            }
                        }
                        
                        Rectangle {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.bottom: parent.bottom
                            height: 1
                            color: Qt.rgba(0, 0, 0, 0.1)
                        }
                        
                        Text {
                            anchors.left: parent.left
                            anchors.leftMargin: 16
                            anchors.verticalCenter: parent.verticalCenter
                            text: "Categories"
                            font.family: "Segoe UI"
                            font.pixelSize: 16
                            font.weight: Font.DemiBold
                            color: "#333333"
                        }
                    }
                    
                    // Category Tree
                    CategoryTree {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                    }
                    
                    // Bottom Actions
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 60
                        color: "transparent"
                        
                        Rectangle {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.top: parent.top
                            height: 1
                            color: Qt.rgba(0, 0, 0, 0.1)
                        }
                        
                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 12
                            spacing: 8
                            
                            CustomButton {
                                text: "Add"
                                iconSource: "qrc:/icons/add.svg"
                                Layout.fillWidth: true
                                onClicked: {

                                    focus = true

                                    addCategoryDialog.open()

                                }
                            }
                            
                            CustomButton {
                                text: "Delete"
                                iconSource: "qrc:/icons/delete.svg"
                                Layout.fillWidth: true
                                enabled: projectManager.currentCategoryId !== 1
                                onClicked: {

                                    focus = true

                                    projectManager.deleteCategory(projectManager.currentCategoryId)

                                }
                            }
                        }
                    }
                }
            }
        }
        
        // Middle Panel - File List
        Rectangle {
            id: middlePanel
            Layout.fillHeight: true
            Layout.fillWidth: true
            color: "#ffffff"
            border.width: 1
            border.color: Qt.rgba(0, 0, 0, 0.1)
            
            ColumnLayout {
                anchors.fill: parent
                spacing: 0
                
                // Header with Move To button
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 56
                    color: "transparent"
                    
                    MouseArea {
                        anchors.fill: parent
                        z: -1
                        propagateComposedEvents: true
                        
                        onClicked: (mouse) => {

                        
                            focus = true

                            parent.forceActiveFocus()
                            mouse.accepted = false

                        
                        }
                        
                    }
                    
                    Rectangle {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.bottom: parent.bottom
                        height: 1
                        color: Qt.rgba(0, 0, 0, 0.1)
                    }
                    
                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 16
                        anchors.rightMargin: 16
                        spacing: 12
                        
                        Text {
                            text: "Files"
                            font.family: "Segoe UI"
                            font.pixelSize: 16
                            font.weight: Font.DemiBold
                            color: "#333333"
                            Layout.fillWidth: true
                        }
                        
                        CustomButton {
                            text: "Move To"
                            iconSource: "qrc:/icons/folder.svg"
                            enabled: selectedModIds.length > 0 || projectManager.currentFile.id > 0
                            onClicked: {

                                focus = true

                                moveToDialog.open()

                            }
                        }
                    }
                }
                
                // File List with search
                FileList {
                    id: fileList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    selectedModIds: parent.parent.parent.parent.selectedModIds
                    searchQuery: parent.parent.parent.parent.searchQuery
                    onSelectedModIdsChanged: parent.parent.parent.parent.selectedModIds = selectedModIds
                    onSearchQueryChanged: parent.parent.parent.parent.searchQuery = searchQuery
                }
                
                // Bottom Actions - changes based on selection
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 60
                    color: "transparent"
                    
                    MouseArea {
                        anchors.fill: parent
                        z: -1
                        propagateComposedEvents: true
                        
                        onClicked: (mouse) => {

                        
                            focus = true

                            parent.forceActiveFocus()
                            mouse.accepted = false

                        
                        }
                        
                    }
                    
                    Rectangle {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: parent.top
                        height: 1
                        color: Qt.rgba(0, 0, 0, 0.1)
                    }
                    
                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 12
                        spacing: 8
                        
                        // Multi-select mode
                        Item {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            visible: selectedModIds.length > 0
                            
                            RowLayout {
                                anchors.fill: parent
                                spacing: 8
                                
                                Text {
                                    text: selectedModIds.length + " selected"
                                    font.family: "Segoe UI"
                                    font.pixelSize: 14
                                    font.weight: Font.Medium
                                    color: "#4285f4"
                                }
                                
                                Item { Layout.fillWidth: true }
                                
                                CustomButton {
                                    text: "Enable"
                                    iconSource: "qrc:/icons/enable.svg"
                                    onClicked: {

                                        focus = true

                                        projectManager.bulkEnable(selectedModIds)
                                        selectedModIds = []

                                    }
                                }
                                
                                CustomButton {
                                    text: "Disable"
                                    iconSource: "qrc:/icons/disable.svg"
                                    onClicked: {

                                        focus = true

                                        projectManager.bulkDisable(selectedModIds)
                                        selectedModIds = []

                                    }
                                }
                                
                                CustomButton {
                                    text: "Delete"
                                    iconSource: "qrc:/icons/delete.svg"
                                    onClicked: {

                                        focus = true

                                        projectManager.bulkDelete(selectedModIds)
                                        selectedModIds = []

                                    }
                                }
                            }
                        }
                        
                        // Single file mode
                        Item {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            visible: selectedModIds.length === 0
                            
                            RowLayout {
                                anchors.fill: parent
                                spacing: 8
                                
                                CustomButton {
                                    text: "Add"
                                    iconSource: "qrc:/icons/add.svg"
                                    Layout.fillWidth: true
                                    onClicked: {

                                        focus = true

                                        addFileDialog.open()

                                    }
                                }
                                
                                CustomButton {
                                    text: projectManager.currentFile.enabled ? "Disable" : "Enable"
                                    iconSource: projectManager.currentFile.enabled ? "qrc:/icons/disable.svg" : "qrc:/icons/enable.svg"
                                    Layout.fillWidth: true
                                    enabled: projectManager.currentFile.id > 0
                                    onClicked: {

                                        focus = true

                                        projectManager.toggleFile(projectManager.currentFile.id)

                                    }
                                }
                                
                                CustomButton {
                                    text: "Delete"
                                    iconSource: "qrc:/icons/delete.svg"
                                    Layout.fillWidth: true
                                    enabled: projectManager.currentFile.id > 0
                                    onClicked: {

                                        focus = true

                                        projectManager.deleteFile(projectManager.currentFile.id)

                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        
        // Resize Handle 2 - only visible when single file selected
        Rectangle {
            Layout.preferredWidth: 4
            Layout.fillHeight: true
            color: resizeHandle2.containsMouse ? Qt.rgba(66/255, 133/255, 244/255, 0.2) : Qt.rgba(0, 0, 0, 0.05)
            visible: projectManager.currentFile.id > 0 && selectedModIds.length === 0
            
            MouseArea {
                id: resizeHandle2
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.SizeHorCursor
            }
        }
        
        // Right Panel - File Details (only when single file selected)
        Rectangle {
            id: rightPanel
            Layout.fillHeight: true
            Layout.minimumWidth: 300
            Layout.preferredWidth: 400
            Layout.maximumWidth: 600
            color: "#ffffff"
            border.width: 1
            border.color: Qt.rgba(0, 0, 0, 0.1)
            visible: projectManager.currentFile.id > 0 && selectedModIds.length === 0
            
            FileDetailsPanel {
                anchors.fill: parent
            }
        }
    }
    
    // Toggle tab - overlay, not in layout (like a sticky note tab)
    Rectangle {
        x: categoryPanelExpanded ? 240 : 0
        y: 35
        width: 20
        height: 32
        color: "#ffffff"
        radius: 3
        z: 1000
        border.width: 1
        border.color: Qt.rgba(0, 0, 0, 0.15)
        
        Behavior on x {
            NumberAnimation { duration: 250; easing.type: Easing.InOutQuad }
        }
        
        Image {
            anchors.centerIn: parent
            width: 14
            height: 14
            source: categoryPanelExpanded ? "qrc:/icons/collapse.svg" : "qrc:/icons/expand.svg"
            fillMode: Image.PreserveAspectFit
            
            layer.enabled: true
            layer.effect: MultiEffect {
                brightness: 0.0
                colorization: 1.0
                colorizationColor: "#666666"
            }
        }
        
        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            onClicked: {

                focus = true

                categoryPanelExpanded = !categoryPanelExpanded

            }
        }
        
        // Shadow for depth
        layer.enabled: true
        layer.effect: MultiEffect {
            shadowEnabled: true
            shadowBlur: 0.4
            shadowOpacity: 0.2
            shadowVerticalOffset: 2
            shadowHorizontalOffset: 2
        }
    }
    
    // Add Category Dialog
    Rectangle {
        id: addCategoryDialog
        anchors.fill: parent
        color: Qt.rgba(0, 0, 0, 0.5)
        visible: false
        z: 1000
        
        function open() {
            categoryNameInput.text = ""
            visible = true
            categoryNameInput.forceActiveFocus()
        }
        
        function close() {
            visible = false
        }
        
        MouseArea {
            anchors.fill: parent
            onClicked: {

                focus = true

                addCategoryDialog.close()

            }
        }
        
        Rectangle {
            anchors.centerIn: parent
            width: 400
            height: 180
            color: "#ffffff"
            radius: 12
            
            MouseArea {
                anchors.fill: parent
                onClicked: {

                    focus = true
}

                }
            
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 20
                
                Text {
                    text: "Add Category"
                    font.family: "Segoe UI"
                    font.pixelSize: 20
                    font.weight: Font.Bold
                    color: "#333333"
                }
                
                Rectangle {
                    Layout.fillWidth: true
                    height: 44
                    color: Qt.rgba(255, 255, 255, 0.8)
                    border.width: categoryNameInput.activeFocus ? 2 : 1
                    border.color: categoryNameInput.activeFocus ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15)
                    radius: 8
                    
                    TextInput {
                        id: categoryNameInput
                        anchors.fill: parent
                        anchors.leftMargin: 16
                        anchors.rightMargin: 16
                        verticalAlignment: TextInput.AlignVCenter
                        font.family: "Segoe UI"
                        font.pixelSize: 14
                        color: "#333333"
                        selectByMouse: true
                        
                        Keys.onReturnPressed: {
                            if (text.trim() !== "") {
                                projectManager.createCategory(text, projectManager.currentCategoryId)
                                addCategoryDialog.close()
                            }
                        }
                        Keys.onEscapePressed: addCategoryDialog.close()
                    }
                }
                
                RowLayout {
                    Layout.alignment: Qt.AlignRight
                    spacing: 12
                    
                    Rectangle {
                        implicitWidth: 80
                        implicitHeight: 36
                        color: createCategoryMouseArea.containsMouse ? "#1a73e8" : "#4285f4"
                        radius: 6
                        opacity: categoryNameInput.text.trim() === "" ? 0.5 : 1.0
                        
                        Text {
                            anchors.centerIn: parent
                            text: "Create"
                            font.family: "Segoe UI"
                            font.pixelSize: 14
                            font.weight: Font.Medium
                            color: "#ffffff"
                        }
                        
                        MouseArea {
                            id: createCategoryMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: categoryNameInput.text.trim() === "" ? Qt.ArrowCursor : Qt.PointingHandCursor
                            enabled: categoryNameInput.text.trim() !== ""
                            onClicked: {

                                focus = true

                                projectManager.createCategory(categoryNameInput.text, projectManager.currentCategoryId)
                                addCategoryDialog.close()

                            }
                        }
                    }
                }
            }
        }
    }
    
    // Add File Dialog  
    Rectangle {
        id: addFileDialog
        anchors.fill: parent
        color: Qt.rgba(0, 0, 0, 0.5)
        visible: false
        z: 1000
        
        function open() {
            fileNameInput.text = ""
            visible = true
            fileNameInput.forceActiveFocus()
        }
        
        function close() {
            visible = false
        }
        
        MouseArea {
            anchors.fill: parent
            onClicked: {

                focus = true

                addFileDialog.close()

            }
        }
        
        Rectangle {
            anchors.centerIn: parent
            width: 400
            height: 180
            color: "#ffffff"
            radius: 12
            
            MouseArea {
                anchors.fill: parent
                onClicked: {

                    focus = true
}

                }
            
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 24
                spacing: 20
                
                Text {
                    text: "Add File"
                    font.family: "Segoe UI"
                    font.pixelSize: 20
                    font.weight: Font.Bold
                    color: "#333333"
                }
                
                Rectangle {
                    Layout.fillWidth: true
                    height: 44
                    color: Qt.rgba(255, 255, 255, 0.8)
                    border.width: fileNameInput.activeFocus ? 2 : 1
                    border.color: fileNameInput.activeFocus ? "#4285f4" : Qt.rgba(0, 0, 0, 0.15)
                    radius: 8
                    
                    TextInput {
                        id: fileNameInput
                        anchors.fill: parent
                        anchors.leftMargin: 16
                        anchors.rightMargin: 16
                        verticalAlignment: TextInput.AlignVCenter
                        font.family: "Segoe UI"
                        font.pixelSize: 14
                        color: "#333333"
                        selectByMouse: true
                        
                        Keys.onReturnPressed: {
                            if (text.trim() !== "") {
                                projectManager.createFile(text, projectManager.currentCategoryId)
                                addFileDialog.close()
                            }
                        }
                        Keys.onEscapePressed: addFileDialog.close()
                    }
                }
                
                RowLayout {
                    Layout.alignment: Qt.AlignRight
                    spacing: 12
                    
                    Rectangle {
                        implicitWidth: 80
                        implicitHeight: 36
                        color: createFileMouseArea.containsMouse ? "#1a73e8" : "#4285f4"
                        radius: 6
                        opacity: fileNameInput.text.trim() === "" ? 0.5 : 1.0
                        
                        Text {
                            anchors.centerIn: parent
                            text: "Create"
                            font.family: "Segoe UI"
                            font.pixelSize: 14
                            font.weight: Font.Medium
                            color: "#ffffff"
                        }
                        
                        MouseArea {
                            id: createFileMouseArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: fileNameInput.text.trim() === "" ? Qt.ArrowCursor : Qt.PointingHandCursor
                            enabled: fileNameInput.text.trim() !== ""
                            onClicked: {

                                focus = true

                                projectManager.createFile(fileNameInput.text, projectManager.currentCategoryId)
                                addFileDialog.close()

                            }
                        }
                    }
                }
            }
        }
    }
    
    // Move To Dialog
    Rectangle {
        id: moveToDialog
        anchors.fill: parent
        color: Qt.rgba(0, 0, 0, 0.5)
        visible: false
        z: 1000
        
        function open() {
            visible = true
        }
        
        function close() {
            visible = false
        }
        
        MouseArea {
            anchors.fill: parent
            onClicked: {

                focus = true

                moveToDialog.close()

            }
        }
        
        Rectangle {
            anchors.centerIn: parent
            width: 400
            height: 400
            color: "#ffffff"
            radius: 12
            
            MouseArea {
                anchors.fill: parent
                onClicked: {

                    focus = true
}

                }
            
            ColumnLayout {
                anchors.fill: parent
                spacing: 0
                
                // Header
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 60
                    color: "transparent"
                    
                    Rectangle {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.bottom: parent.bottom
                        height: 1
                        color: Qt.rgba(0, 0, 0, 0.1)
                    }
                    
                    Text {
                        anchors.centerIn: parent
                        text: "Move To Category"
                        font.family: "Segoe UI"
                        font.pixelSize: 20
                        font.weight: Font.Bold
                        color: "#333333"
                    }
                }
                
                // Category list
                ScrollView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    
                    ListView {
                        anchors.fill: parent
                        model: projectManager.categories
                        spacing: 4
                        
                        delegate: Rectangle {
                            width: ListView.view.width
                            height: 44
                            color: moveToMouseArea.containsMouse ? Qt.rgba(0, 0, 0, 0.05) : "transparent"
                            
                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 16 + (modelData.parentId > 0 ? 20 : 0)
                                anchors.rightMargin: 16
                                spacing: 12
                                
                                Image {
                                    width: 20
                                    height: 20
                                    source: "qrc:/icons/folder.svg"
                                    fillMode: Image.PreserveAspectFit
                                }
                                
                                Text {
                                    text: modelData.name || ""
                                    font.family: "Segoe UI"
                                    font.pixelSize: 14
                                    color: "#333333"
                                    Layout.fillWidth: true
                                }
                            }
                            
                            MouseArea {
                                id: moveToMouseArea
                                anchors.fill: parent
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: {

                                    focus = true

                                    if (selectedModIds.length > 0) {
                                        projectManager.moveFiles(selectedModIds, modelData.id)
                                        selectedModIds = []

                                } else if (projectManager.currentFile.id > 0) {
                                        projectManager.moveFiles([projectManager.currentFile.id], modelData.id)
                                    }
                                    moveToDialog.close()
                                }
                            }
                        }
                    }
                }
                
                // Footer
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 60
                    color: "transparent"
                    
                    Rectangle {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: parent.top
                        height: 1
                        color: Qt.rgba(0, 0, 0, 0.1)
                    }
                    
                    RowLayout {
                        anchors.centerIn: parent
                        spacing: 12
                        
                        CustomButton {
                            text: "Cancel"
                            onClicked: {

                                focus = true

                                moveToDialog.close()

                            }
                        }
                    }
                }
            }
        }
    }
}
