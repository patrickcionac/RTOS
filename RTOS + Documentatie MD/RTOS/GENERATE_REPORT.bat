@echo off
cls
echo ================================================================================
echo              RTOS - Generator Raport Distributie Task-uri
echo ================================================================================
echo.

REM Verifica daca exista sesiuni
if not exist sesiuni\output_session_*.txt (
    echo [ERROR] No session files found!
    echo.
    echo Please run START_QEMU.bat first.
    echo.
    pause
    exit /b 1
)

REM Afiseaza sesiunile disponibile
echo Available sessions:
echo.
dir /b sesiuni\output_session_*.txt 2>nul
echo.

REM Cere numarul sesiunii
set /p SESSION_NUM="Enter session number (or press Enter for latest): "

REM Daca nu a introdus nimic, gaseste ultima sesiune
if "%SESSION_NUM%"=="" (
    set SESSION_NUM=1
    :FIND_LATEST
    if exist "sesiuni\output_session_%SESSION_NUM%.txt" (
        set LATEST=%SESSION_NUM%
        set /a SESSION_NUM+=1
        goto FIND_LATEST
    )
    set SESSION_NUM=%LATEST%
    echo.
    echo Using latest session: #%SESSION_NUM%
)

echo.
echo Generating report...
echo.

REM Ruleaza scriptul PowerShell
powershell -ExecutionPolicy Bypass -File "generate_report.ps1" -SessionNumber %SESSION_NUM%

REM Afiseaza raportul
if exist "sesiuni\distributie_taskuri_sesiunea_%SESSION_NUM%.txt" (
    echo.
    echo ================================================================================
    echo Report Content:
    echo ================================================================================
    type sesiuni\distributie_taskuri_sesiunea_%SESSION_NUM%.txt
) else (
    echo.
    echo [ERROR] Report generation failed!
)

echo.
pause
