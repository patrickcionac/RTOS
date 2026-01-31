@echo off
cls
echo ================================================================================
echo                          RTOS - QEMU EMULATOR
echo ================================================================================
echo.

REM Verificare QEMU instalat
where qemu-system-arm >nul 2>&1
if errorlevel 1 (
    echo [ERROR] QEMU not found!
    echo.
    echo Install QEMU:
    echo   Download from: https://qemu.weilnetz.de/w64/
    echo   Or use: choco install qemu
    echo.
    pause
    exit /b 1
)

REM Verificare rtos.elf exista
if not exist rtos.elf (
    echo [ERROR] rtos.elf not found!
    echo.
    echo Please compile first:
    echo   make all
    echo.
    pause
    exit /b 1
)

REM ================================================================================
REM Creaza folder sesiuni daca nu exista
REM ================================================================================
if not exist sesiuni mkdir sesiuni

REM ================================================================================
REM Gaseste urmatorul numar de sesiune disponibil
REM ================================================================================
set SESSION_NUM=1
:FIND_SESSION
if exist "sesiuni\output_session_%SESSION_NUM%.txt" (
    set /a SESSION_NUM+=1
    goto FIND_SESSION
)

set OUTPUT_FILE=sesiuni\output_session_%SESSION_NUM%.txt

echo [OK] QEMU found
echo [OK] rtos.elf found
echo [OK] Output will be saved to: %OUTPUT_FILE%
echo.
echo ================================================================================
echo                           STARTING QEMU...
echo ================================================================================
echo.
echo Machine: Netduino Plus 2 (STM32F4 Cortex-M4)
echo Session: #%SESSION_NUM%
echo.
echo INSTRUCTIONS:
echo   1. QEMU will start and show output below
echo   2. Output is saved to: %OUTPUT_FILE%
echo   3. Let it run for 5-10 seconds
echo   4. Press Ctrl+C to stop QEMU
echo   5. If Ctrl+C doesn't work, close the window manually
echo.
echo ================================================================================
echo.

REM Porneste QEMU cu output in fisier - apoi afiseaza fisierul LIVE
echo Starting QEMU in background...
echo.

REM Metoda 1: Porneste QEMU in background si salveaza output
start /B "" qemu-system-arm -M netduinoplus2 -kernel rtos.elf -semihosting -nographic > "%OUTPUT_FILE%" 2>&1

REM Asteapta putin pentru ca QEMU sa porneasca
timeout /t 1 /nobreak > nul

REM Afiseaza fisierul in timp real folosind PowerShell
echo ================================================================================
echo LIVE OUTPUT (Press Ctrl+C to stop viewing, then press any key to stop QEMU)
echo ================================================================================
echo.

powershell -Command "Get-Content '%OUTPUT_FILE%' -Wait -Tail 50"

REM Dupa ce user-ul apasa Ctrl+C, opreste QEMU
echo.
echo.
echo ================================================================================
echo Stopping QEMU...
echo ================================================================================
taskkill /IM qemu-system-arm.exe /F > nul 2>&1

REM Asteapta putin pentru ca procesul sa se inchida
timeout /t 1 /nobreak > nul

echo.
echo ================================================================================
echo QEMU stopped
echo ================================================================================
echo.
echo Output saved to: %OUTPUT_FILE%
echo Session: #%SESSION_NUM%
echo.
echo To view the complete log:
echo   type %OUTPUT_FILE% ^| more
echo   notepad %OUTPUT_FILE%
echo.
echo To generate task distribution report:
echo   GENERATE_REPORT.bat
echo.
pause
