@echo off
title Battle Scene Game - GUI
color 0A

echo Compilando y ejecutando Battle Scene Game...
echo.

REM Compilar el proyecto con Maven
call mvn clean package

if errorlevel 1 (
    color 0C
    echo.
    echo ERROR: La compilacion fallo
    echo Por favor, verifique que tenga Maven y Java instalados correctamente
    pause
    exit /b 1
)

REM Ejecutar el juego
echo.
echo Iniciando el juego...
echo.

mvn javafx:run

if errorlevel 1 (
    color 0C
    echo.
    echo ERROR: No se pudo iniciar el juego
    echo Verifique que tenga JavaFX instalado correctamente
    pause
    exit /b 1
)

pause