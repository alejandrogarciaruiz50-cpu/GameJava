@echo off
title Generando Ejecutable del Juego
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
echo Creando ejecutable del juego...
echo.

mkdir dist 2>nul

jpackage --type exe ^
  --input target ^
  --main-jar battle-scene-demo.jar ^
  --main-class com.innovacab.game.scene.StandaloneBattleSceneDemo ^
  --name "BattleSceneGame" ^
  --dest dist ^
  --description "Battle Scene Game - INNOVACAB" ^
  --vendor "INNOVACAB" ^
  --win-console

if errorlevel 1 (
    color 0C
    echo.
    echo ERROR: No se pudo crear el ejecutable
    echo Asegurese de tener JDK 17 o superior instalado
) else (
    color 0A
    echo.
    echo Ejecutable creado exitosamente!
    echo Puede encontrarlo en la carpeta 'dist'
)

echo.
echo Presione cualquier tecla para salir...
pause >nul