@echo off
set "MARIADB=C:\Program Files\MariaDB\MariaDB Connector C 64-bit"
set "PATH=%MARIADB%\lib;%PATH%"
set "MARIADB_TLS_DISABLE_PEER_VERIFICATION=1"
if not exist .env (
    echo Missing local .env file. Create one with EXPENSE_DB_USER and EXPENSE_DB_PASSWORD.
    exit /b 1
)
for /f "usebackq eol=# tokens=1,* delims==" %%A in (".env") do set "%%A=%%B"
call build.bat
if %ERRORLEVEL% NEQ 0 exit /b %ERRORLEVEL%
expense_tracker.exe
