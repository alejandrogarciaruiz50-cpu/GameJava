@echo off
title Battle Scene Game
color 0A

echo Iniciando Battle Scene Game...
echo.

cd "%~dp0"
if exist "target\battle-scene-demo.jar" (
    start javaw -jar target\battle-scene-demo.jar
) else (
    color 0C
    echo ERROR: No se encuentra el archivo del juego
    echo Asegurese de que el archivo battle-scene-demo.jar exista en la carpeta target
    echo.
    pause
)