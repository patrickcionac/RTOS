@echo off
cls
echo ================================================================================
echo                    RTOS - Clean All Sessions
echo ================================================================================
echo.
echo WARNING: This will DELETE all session files:
echo   - All output_session_*.txt files
echo   - All distributie_taskuri_sesiunea_*.txt files
echo.
echo The next session will start from #1 again.
echo.
echo ================================================================================
echo.

REM Verifică dacă există sesiuni
if not exist sesiuni\output_session_*.txt (
    echo No session files found - nothing to delete.
    echo.
    pause
    exit /b 0
)

REM Afișează câte sesiuni vor fi șterse
echo Current sessions:
dir /b sesiuni\output_session_*.txt 2>nul | find /c /v ""
echo.

set /p CONFIRM="Are you sure you want to DELETE ALL sessions? (yes/no): "

if /i not "%CONFIRM%"=="yes" (
    echo.
    echo Operation cancelled.
    echo.
    pause
    exit /b 0
)

echo.
echo ================================================================================
echo Deleting all sessions...
echo ================================================================================
echo.

REM Șterge toate fișierele de sesiune
if exist sesiuni\output_session_*.txt (
    del /q sesiuni\output_session_*.txt
    echo [OK] Deleted all output_session_*.txt files
)

REM Șterge toate rapoartele de distribuție
if exist sesiuni\distributie_taskuri_sesiunea_*.txt (
    del /q sesiuni\distributie_taskuri_sesiunea_*.txt
    echo [OK] Deleted all distributie_taskuri_sesiunea_*.txt files
)

REM Șterge și fișierele HTML dacă există
if exist sesiuni\distributie_taskuri_sesiunea_*.html (
    del /q sesiuni\distributie_taskuri_sesiunea_*.html
    echo [OK] Deleted all HTML reports (if any)
)

echo.
echo ================================================================================
echo Cleanup complete!
echo ================================================================================
echo.
echo All sessions have been deleted.
echo Next session will be: #1
echo.
echo Remaining files in sesiuni folder:
dir /b sesiuni 2>nul
echo.
pause
