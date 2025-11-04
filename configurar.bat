@echo off
title Configuración de Battle Scene Game
color 0A

echo Configurando Battle Scene Game...
echo.

cd "%~dp0"

REM Crear directorio lib si no existe
if not exist "lib" mkdir lib

REM Descargar JavaFX SDK
echo Descargando JavaFX SDK...
powershell -Command "& {Invoke-WebRequest -Uri 'https://download2.gluonhq.com/openjfx/21.0.1/openjfx-21.0.1_windows-x64_bin-sdk.zip' -OutFile 'javafx-sdk.zip'}"

REM Extraer JavaFX SDK
echo Extrayendo JavaFX SDK...
powershell -Command "& {Expand-Archive -Path 'javafx-sdk.zip' -DestinationPath 'temp' -Force}"

REM Copiar DLLs necesarias
echo Copiando archivos necesarios...
xcopy /Y "temp\javafx-sdk-21.0.1\lib\*.jar" "lib\"
xcopy /Y "temp\javafx-sdk-21.0.1\bin\*.dll" "lib\"

REM Limpiar archivos temporales
echo Limpiando archivos temporales...
rmdir /S /Q temp
del javafx-sdk.zip

echo.
echo Configuración completada!
echo Ahora puede ejecutar el juego usando ejecutar-gui.bat
echo.
pause