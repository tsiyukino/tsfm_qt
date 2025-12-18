@echo off
echo Cleaning build directory...
if exist build (
    rmdir /s /q build
    echo Build directory deleted.
) else (
    echo No build directory found.
)
echo Done.
pause
