@echo off
title Battle Scene Game
color 0A

echo Compilando y ejecutando Battle Scene Game...
echo.

REM Crear directorios necesarios
if not exist "target\classes" mkdir target\classes

REM Compilar el juego
javac -d target\classes src\main\java\com\innovacab\game\scene\SimpleGameDemo.java

if errorlevel 1 (
    color 0C
    echo.
    echo ERROR: La compilación falló
    pause
    exit /b 1
)

REM Ejecutar el juego
java -cp target\classes com.innovacab.game.scene.SimpleGameDemo

pause