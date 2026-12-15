@echo off
echo ===================================================
echo   Compiling Simple C++ Expense Tracker
echo ===================================================

set "MARIADB=C:\Program Files\MariaDB\MariaDB Connector C 64-bit"
set "PATH=%MARIADB%\lib;%PATH%"
g++ -O2 -std=c++17 main.cpp -I"%MARIADB%\include" -L"%MARIADB%\lib" -lmariadb -o expense_tracker.exe
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Build failed!
    pause
    exit /b %ERRORLEVEL%
)

echo Build succeeded.
