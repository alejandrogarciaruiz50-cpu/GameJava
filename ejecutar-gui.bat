@echo off
title Battle Scene Game - GUI
color 0A

echo Iniciando Battle Scene Game GUI...
echo.

cd "%~dp0"

REM Verificar Java
java -version >nul 2>&1
if errorlevel 1 (
    color 0C
    echo ERROR: Java no esta instalado o no esta en el PATH
    echo Por favor, instale Java y asegurese de que este en el PATH del sistema
    pause
    exit /b 1
)

REM Verificar que exista el JAR
if not exist "target\battle-scene-demo.jar" (
    color 0C
    echo ERROR: No se encuentra el archivo del juego
    echo Asegurese de que el archivo battle-scene-demo.jar exista en la carpeta target
    pause
    exit /b 1
)

REM Ejecutar con JavaFX
java --module-path "%~dp0lib" ^
     --add-modules javafx.controls,javafx.fxml ^
     -jar target\battle-scene-demo.jar