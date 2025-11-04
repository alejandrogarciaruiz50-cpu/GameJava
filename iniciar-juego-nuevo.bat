@echo off
title Battle Scene Game
color 0A

echo Iniciando Battle Scene Game...
echo.

REM Verificar que exista el directorio de JavaFX
if not exist "lib\javafx-sdk-21.0.1\lib" (
    color 0C
    echo ERROR: No se encuentra JavaFX
    echo Por favor, ejecute primero configurar-juego.bat
    pause
    exit /b 1
)

REM Ejecutar el juego
java --module-path lib\javafx-sdk-21.0.1\lib --add-modules javafx.controls,javafx.fxml -cp target/classes com.innovacab.game.scene.BattleSceneGUI

if errorlevel 1 (
    color 0C
    echo.
    echo ERROR: No se pudo iniciar el juego
    echo Verifique que Java esté instalado correctamente
    pause
    exit /b 1
)

pause