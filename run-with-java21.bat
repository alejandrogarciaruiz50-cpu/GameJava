@echo off
setlocal enabledelayedexpansion

echo Iniciando Battle Scene Game...
echo.

:: Verificar Java
java -version 2>&1 | findstr "21.0.9"
if errorlevel 1 (
    echo Error: Se requiere Java 21.0.9
    echo Tu versión de Java:
    java -version
    pause
    exit /b 1
)

:: Limpiar y compilar el proyecto
echo Compilando el proyecto...
call mvn clean package
if errorlevel 1 (
    echo Error: Falló la compilación
    pause
    exit /b 1
)

:: Crear directorio para bibliotecas si no existe
if not exist "target\libs" mkdir "target\libs"

:: Ejecutar el juego
echo.
echo Iniciando el juego...
java --module-path "target/libs" ^
     --add-modules javafx.controls,javafx.fxml,javafx.graphics,javafx.media,javafx.base ^
     --enable-preview ^
     -jar target/battle-scene-game-1.0-SNAPSHOT.jar

if errorlevel 1 (
    echo.
    echo Error al ejecutar el juego. Intentando método alternativo...
    echo.
    mvn javafx:run
)

pause