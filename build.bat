@echo off
echo ===================================================
echo   Compiling Simple C++ Expense Tracker
echo ===================================================

g++ -O2 -std=c++17 -static -static-libgcc -static-libstdc++ main.cpp sqlite3.o -o expense_tracker.exe
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Build failed!
    pause
    exit /b %ERRORLEVEL%
)

echo Build succeeded! Run 'expense_tracker.exe'
pause
