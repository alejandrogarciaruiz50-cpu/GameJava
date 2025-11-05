@echo off
setlocal
echo Starting Battle Scene Game...
echo.
java --enable-preview -jar battle-scene-game-1.0-SNAPSHOT.jar
if errorlevel 1 (
    echo.
    echo Error: Could not start the game. Please make sure Java 21 or later is installed.
    echo You can download it from: https://adoptium.net/temurin/releases/?version=21
)
pause
