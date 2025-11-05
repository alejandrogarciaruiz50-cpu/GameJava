@echo off
setlocal enabledelayedexpansion

echo Ejecutando Battle Scene Game directamente con Java...
echo.

:: Verificar Java
java -version
if errorlevel 1 (
    echo Error: No se puede ejecutar Java
    pause
    exit /b 1
)

:: Crear directorios necesarios
if not exist "target\classes" mkdir "target\classes"
if not exist "target\libs" mkdir "target\libs"

:: Compilar el código fuente
echo Compilando el código fuente...
javac -d "target\classes" ^
      --enable-preview ^
      --release 21 ^
      -cp "lib\*" ^
      src\main\java\com\innovacab\game\scene\*.java

if errorlevel 1 (
    echo Error: Falló la compilación
    pause
    exit /b 1
)

:: Ejecutar el juego
echo.
echo Iniciando el juego...
java --enable-preview ^
     --module-path "lib" ^
     --add-modules javafx.controls,javafx.fxml,javafx.graphics,javafx.media,javafx.base ^
     -cp "target\classes;lib\*" ^
     com.innovacab.game.scene.BattleSceneGUI

pause