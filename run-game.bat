@echo off
setlocal enabledelayedexpansion

echo Iniciando Battle Scene Game...
echo.

:: Asegurarse de que estamos usando Java 21
set "JAVA_HOME=C:\Program Files\Eclipse Adoptium\jdk-21.0.9.10-hotspot"
set "PATH=%JAVA_HOME%\bin;%PATH%"

:: Compilar y ejecutar con Maven
call mvn clean javafx:run

if errorlevel 1 (
    echo.
    echo Error al ejecutar el juego. Por favor, asegúrate de que:
    echo 1. Java 21 está instalado correctamente
    echo 2. Las variables de entorno JAVA_HOME y PATH están configuradas
    echo 3. Maven está instalado y configurado correctamente
    echo.
    echo Información del sistema:
    echo ----------------------
    echo Java version:
    java -version
    echo.
    echo Maven version:
    mvn -version
)

pause