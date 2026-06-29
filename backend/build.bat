@echo off
REM Build script for Cab Booking System (Windows)

echo ========================================
echo Building Cab Booking System...
echo ========================================

REM Create directories if they don't exist
if not exist obj mkdir obj
if not exist bin mkdir bin

echo.
echo Compiling source files...
echo.

REM Compile each source file to object file
gcc -Wall -Wextra -Iinclude -g -c src/min_heap.c -o obj/min_heap.o
if %ERRORLEVEL% NEQ 0 goto :error

gcc -Wall -Wextra -Iinclude -g -c src/hash_table.c -o obj/hash_table.o
if %ERRORLEVEL% NEQ 0 goto :error

gcc -Wall -Wextra -Iinclude -g -c src/graph.c -o obj/graph.o
if %ERRORLEVEL% NEQ 0 goto :error

gcc -Wall -Wextra -Iinclude -g -c src/dijkstra.c -o obj/dijkstra.o
if %ERRORLEVEL% NEQ 0 goto :error

gcc -Wall -Wextra -Iinclude -g -c src/priority_queue.c -o obj/priority_queue.o
if %ERRORLEVEL% NEQ 0 goto :error

gcc -Wall -Wextra -Iinclude -g -c src/linked_list.c -o obj/linked_list.o
if %ERRORLEVEL% NEQ 0 goto :error

gcc -Wall -Wextra -Iinclude -g -c src/queue.c -o obj/queue.o
if %ERRORLEVEL% NEQ 0 goto :error

gcc -Wall -Wextra -Iinclude -g -c src/cab_service.c -o obj/cab_service.o
if %ERRORLEVEL% NEQ 0 goto :error

gcc -Wall -Wextra -Iinclude -g -c src/main.c -o obj/main.o
if %ERRORLEVEL% NEQ 0 goto :error

echo.
echo Linking object files...
echo.

REM Link all object files together
gcc obj/min_heap.o obj/hash_table.o obj/graph.o obj/dijkstra.o obj/priority_queue.o obj/linked_list.o obj/queue.o obj/cab_service.o obj/main.o -o bin/cab_booking_system.exe -lm
if %ERRORLEVEL% NEQ 0 goto :error

echo.
echo ========================================
echo Build successful! Executable: bin\cab_booking_system.exe
echo ========================================
echo.
echo To run the program, type: bin\cab_booking_system.exe
echo.
goto :end

:error
echo.
echo ========================================
echo Build failed! Check errors above.
echo ========================================
echo.
pause
exit /b 1

:end
