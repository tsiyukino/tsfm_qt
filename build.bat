@echo off
REM Build script for TSFM QML

echo ========================================
echo Building TS File Manager (QML)
echo ========================================

REM Set Qt paths
set QT_PATH=C:/Qt/6.10.1/mingw_64
set MINGW_PATH=C:/Qt/Tools/mingw1310_64
set PATH=%MINGW_PATH%/bin;%QT_PATH%/bin;%PATH%

echo Using Qt from: %QT_PATH%
echo Using MinGW from: %MINGW_PATH%
echo.

REM Create build directory
if not exist build mkdir build
cd build

REM Configure with CMake
echo Configuring with CMake...
cmake -G "MinGW Makefiles" ^
    -DCMAKE_PREFIX_PATH=%QT_PATH% ^
    -DCMAKE_C_COMPILER=%MINGW_PATH%/bin/gcc.exe ^
    -DCMAKE_CXX_COMPILER=%MINGW_PATH%/bin/g++.exe ^
    -DCMAKE_BUILD_TYPE=Release ..

if %errorlevel% neq 0 (
    echo CMake configuration failed!
    cd ..
    pause
    exit /b 1
)

REM Build
echo.
echo ========================================
echo Building with MinGW Make...
echo ========================================
mingw32-make -j4

if %errorlevel% neq 0 (
    echo Build failed!
    cd ..
    pause
    exit /b 1
)

echo.
echo ========================================
echo Build successful!
echo ========================================
echo.
echo Running windeployqt for QML...
%QT_PATH%/bin/windeployqt.exe --release --no-translations --qmldir ../qml TSFM.exe

echo.
echo ========================================
echo Deployment complete!
echo Executable: build\TSFM.exe
echo ========================================
echo.

cd ..
pause
