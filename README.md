# TSFM - File Manager (QML Version)

Qt Quick/QML-based file manager with modern UI.

## Project Structure

```
TSFM_FINAL/
├── CMakeLists.txt          # Build configuration
├── build.bat               # Windows build script
├── clean.bat               # Clean build artifacts
├── include/                # C++ header files
│   ├── datastructures.h
│   ├── databasemanager.h
│   ├── projecttype.h
│   └── projectmanager.h
├── src/                    # C++ source files
│   ├── main.cpp
│   ├── datastructures.cpp
│   ├── databasemanager.cpp
│   ├── projecttype.cpp
│   └── projectmanager.cpp
├── qml/                    # QML UI files
│   ├── main.qml
│   ├── Sidebar.qml
│   ├── HomeView.qml
│   ├── ProjectsView.qml
│   ├── ManagerView.qml
│   ├── TagsView.qml
│   ├── SettingsView.qml
│   ├── ProjectCard.qml
│   ├── ProjectDialog.qml
│   ├── CategoryTree.qml
│   ├── FileList.qml
│   ├── FileItem.qml
│   └── FileDetailsPanel.qml
└── resources/              # Resources
    ├── resources.qrc
    └── icons/
        └── home.svg
```

## Build Instructions

### Windows

1. **Prerequisites:**
   - Qt 6.10.1 or later with Qt Quick modules
   - MinGW compiler
   - CMake 3.16 or later

2. **Update paths in build.bat:**
   ```batch
   set QT_PATH=C:/Qt/6.10.1/mingw_64
   set MINGW_PATH=C:/Qt/Tools/mingw1310_64
   ```

3. **Build:**
   ```batch
   build.bat
   ```

4. **Run:**
   ```batch
   cd build
   TSFM.exe
   ```

### Linux

```bash
mkdir build
cd build
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/gcc_64 ..
make -j4
./TSFM
```

### macOS

```bash
mkdir build
cd build
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/macos ..
make -j4
./TSFM.app/Contents/MacOS/TSFM
```

## Features

- **Project Management:** Create and manage multiple projects
- **Category Organization:** Hierarchical folder structure
- **File Management:** Add, edit, delete files
- **Enable/Disable:** Toggle files on/off
- **Notes & Tags:** Add metadata to files
- **Modern UI:** Clean QML interface

## Usage

1. Click "Go to Projects" or navigate to Projects view
2. Click "+ Add Project" to create a new project
3. Fill in project details and click OK
4. Click "Open" on a project card to open it
5. Use the Manager view to organize files in categories
6. Click on files to view/edit details in the right panel

## Architecture

- **C++ Backend:** Data management and business logic
- **QML Frontend:** User interface
- **Qt Quick:** Modern declarative UI framework
- **JSON Storage:** Projects and data stored as JSON files

## Editing the UI

All UI is in QML files - edit and save, then restart the app. No C++ recompilation needed!

For visual editing, use Qt Design Studio (download from qt.io).

## Troubleshooting

**"Cannot find source file" error:**
- Verify all .cpp files exist in src/
- Check CMakeLists.txt lists all source files

**QML module not found:**
- Ensure windeployqt runs with --qmldir flag
- Check Qt installation includes Qt Quick modules

**Build fails:**
- Verify Qt paths in build.bat
- Ensure MinGW is correctly installed
- Check CMake version >= 3.16
