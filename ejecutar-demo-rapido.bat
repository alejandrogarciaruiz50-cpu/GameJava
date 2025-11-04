@echo off
title Battle Scene Game - Configuración Rápida
color 0A

echo Configurando Battle Scene Game...
echo.

REM Crear directorios necesarios
if not exist "lib" mkdir lib
if not exist "target\classes" mkdir target\classes

REM Compilar las clases principales
echo Compilando el código...
javac -d target/classes src/main/java/com/innovacab/game/scene/SimpleBattleSceneDemo.java

if errorlevel 1 (
    color 0C
    echo.
    echo ERROR: La compilación falló
    pause
    exit /b 1
)

echo.
echo Configuración completada exitosamente!
echo.
echo Iniciando el juego...
echo.

REM Ejecutar el juego
java -cp target/classes com.innovacab.game.scene.SimpleBattleSceneDemo

pause