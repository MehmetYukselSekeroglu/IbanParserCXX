@echo off
REM -----------------------------------------------
REM Clean build folder for setup (Release only)
REM -----------------------------------------------

SET BUILD_DIR=D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release

echo Cleaning build directory: %BUILD_DIR%
cd /d "%BUILD_DIR%"

REM Delete CMake and Ninja generated files
if exist CMakeCache.txt del /f /q CMakeCache.txt
if exist build.ninja del /f /q build.ninja
if exist .ninja_log del /f /q .ninja_log
if exist .ninja_deps del /f /q .ninja_deps
if exist cmake_install.cmake del /f /q cmake_install.cmake
if exist qtcsettings.cmake del /f /q qtcsettings.cmake

REM Delete Debug/Temp folders
rmdir /s /q CMakeFiles
rmdir /s /q IbanParserCXX_autogen
rmdir /s /q Testing
rmdir /s /q .qt
rmdir /s /q .qtc
rmdir /s /q .qtc_clangd
rmdir /s /q .cmake

REM Delete PDB and other debug files
for %%f in (*.pdb) do del /f /q "%%f"

echo Cleanup complete. Only Release files remain.
pause
