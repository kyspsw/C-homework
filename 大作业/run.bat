@echo off
cd /d "%~dp0"
chcp 65001 >nul
where g++ >nul 2>&1
if errorlevel 1 goto visual
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o grid.exe
if errorlevel 1 goto failed
goto start
:visual
where cl >nul 2>&1
if errorlevel 1 goto failed
cl /nologo /EHsc /std:c++17 /utf-8 /O2 main.cpp /Fe:grid.exe
if errorlevel 1 goto failed
:start
grid.exe
pause
exit /b 0
:failed
echo Build failed. Use a C++17 compiler or Visual Studio Developer Command Prompt.
pause
exit /b 1
