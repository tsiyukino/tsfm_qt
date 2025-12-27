@echo off
echo ========================================
echo Cleaning TSFM QML build (keeping Qt files)
echo ========================================
echo.

if exist build (
    echo Cleaning build directory contents...
    
    REM Delete only project files, keep Qt deployment
    if exist build\TSFM.exe del /q build\TSFM.exe
    if exist build\TSFM.pdb del /q build\TSFM.pdb
    if exist build\*.obj del /q build\*.obj
    if exist build\*.o del /q build\*.o
    if exist build\CMakeFiles rmdir /s /q build\CMakeFiles
    if exist build\.cmake rmdir /s /q build\.cmake
    if exist build\CMakeCache.txt del /q build\CMakeCache.txt
    if exist build\cmake_install.cmake del /q build\cmake_install.cmake
    if exist build\compile_commands.json del /q build\compile_commands.json
    if exist build\Makefile del /q build\Makefile
    if exist build\*.dir rmdir /s /q build\*.dir
    
    echo Project files cleaned, Qt files preserved.
) else (
    echo No build directory found.
)

echo.
echo ========================================
echo Clean complete! Qt DLLs preserved.
echo ========================================
echo.
pause
