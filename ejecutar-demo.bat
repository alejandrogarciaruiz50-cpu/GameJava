@echo off
title Ejecutar Battle Scene Demo
color 0A

echo Verificando Java...
java -version 2>nul
if errorlevel 1 (
    color 0C
    echo ERROR: Java no esta instalado o no esta en el PATH
    echo Por favor, instale Java y asegurese de que este en el PATH del sistema
    pause
    exit /b 1
)

echo.
echo Iniciando Battle Scene Demo...
echo.

cd "%~dp0"
if exist "target\battle-scene-demo.jar" (
    java -jar target\battle-scene-demo.jar
    if errorlevel 1 (
        color 0C
        echo.
        echo ERROR: Hubo un problema al ejecutar el programa
        echo Por favor, contacte al soporte tecnico
    )
) else (
    color 0C
    echo ERROR: No se encuentra el archivo battle-scene-demo.jar
    echo Asegurese de que el archivo exista en la carpeta target
)

echo.
echo Presione cualquier tecla para salir...
pause >nul