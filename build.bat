@echo off
gcc -std=c99 -Wall -Wextra -o football_manager.exe main.c player.c stack.c linkedlist.c rating.c complexity.c util.c
if %errorlevel% neq 0 (
    echo Build failed.
) else (
    echo Build OK. Run: football_manager.exe
)
pause
