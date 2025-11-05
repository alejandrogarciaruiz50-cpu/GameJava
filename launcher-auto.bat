@echo off
chcp 65001 > nul
setlocal enabledelayedexpansion

:: Elegir modo de ejecución automático (compilar y ejecutar)
set MODO=1

echo ========================================
echo    Battle Scene Game - Lanzador
echo ========================================
echo.

:: Verificar Java y Maven
echo Verificando entorno de desarrollo...
echo.

echo Versión de Java:
java -version 2>&1
if errorlevel 1 (
    echo [X] Error: Java no está disponible
    exit /b 1
)
echo.

echo Versión de Maven:
mvn -version 2>&1
if errorlevel 1 (
    echo [X] Error: Maven no está disponible
    exit /b 1
)
echo.

echo Iniciando compilación y ejecución automática...
echo.

:: Compilar
echo Compilando el juego...
mvn clean compile package
if errorlevel 1 (
    echo [X] Error durante la compilación
    exit /b 1
)

:: Ejecutar
echo.
echo Ejecutando el juego...
mvn javafx:run
if errorlevel 1 (
    echo Intentando método alternativo...
    java --module-path "target/libs" ^
         --add-modules javafx.controls,javafx.fxml,javafx.graphics,javafx.media,javafx.base ^
         --enable-preview ^
         -jar target/battle-scene-game-1.0-SNAPSHOT.jar
    if errorlevel 1 (
        echo [X] Error durante la ejecución
        exit /b 1
    )
)

echo.
echo Proceso completado
exit /b 0