@echo off
title Battle Scene Game - Configuración
color 0A

echo Configurando Battle Scene Game...
echo.

REM Crear directorio para JavaFX si no existe
if not exist "lib" mkdir lib

REM Descargar JavaFX SDK usando PowerShell
echo Descargando JavaFX...
powershell -Command "& {Add-Type -AssemblyName System.IO.Compression.FileSystem; [System.IO.Compression.ZipFile]::ExtractToDirectory((New-Object System.Net.WebClient).DownloadData('https://download2.gluonhq.com/openjfx/21.0.1/openjfx-21.0.1_windows-x64_bin-sdk.zip'), 'lib')}"

if errorlevel 1 (
    color 0C
    echo.
    echo ERROR: No se pudo descargar JavaFX
    echo Por favor, descargue manualmente desde https://gluonhq.com/products/javafx/
    pause
    exit /b 1
)

REM Compilar el código
echo.
echo Compilando el código...
javac --module-path lib\javafx-sdk-21.0.1\lib --add-modules javafx.controls,javafx.fxml -d target/classes src/main/java/com/innovacab/game/scene/*.java

if errorlevel 1 (
    color 0C
    echo.
    echo ERROR: La compilación falló
    pause
    exit /b 1
)

echo.
echo Configuración completada exitosamente!
echo Puede ejecutar el juego usando iniciar-juego.bat
echo.
pause