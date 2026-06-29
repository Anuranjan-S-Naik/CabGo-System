@echo off
REM Run the Cab Booking System

if not exist bin\cab_booking_system.exe (
    echo Error: Program not built yet!
    echo Please run build.bat first.
    pause
    exit /b 1
)

echo.
echo Starting Cab Booking System...
echo.

bin\cab_booking_system.exe

pause
