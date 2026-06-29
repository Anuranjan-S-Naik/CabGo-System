@echo off
REM Clean build artifacts

echo Cleaning build artifacts...

if exist obj rmdir /s /q obj
if exist bin rmdir /s /q bin

echo Clean complete!
