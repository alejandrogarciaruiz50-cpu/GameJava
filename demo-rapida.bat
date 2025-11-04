@echo off
title Battle Scene Game - Demo Rápida
color 0A

echo Iniciando Demo Rápida del Battle Scene Game...
echo.

REM Compilar el juego
javac -d target\classes src\main\java\com\innovacab\game\scene\SimpleGameDemo.java

REM Crear un archivo de entrada para automatizar las acciones
echo 1 > demo_input.txt
echo 1 >> demo_input.txt
echo 1 >> demo_input.txt
echo 2 >> demo_input.txt
echo 1 >> demo_input.txt
echo 1 >> demo_input.txt
echo 2 >> demo_input.txt
echo 1 >> demo_input.txt
echo 1 >> demo_input.txt
echo 2 >> demo_input.txt
echo 3 >> demo_input.txt

REM Ejecutar el juego con entrada automatizada
java -cp target\classes com.innovacab.game.scene.SimpleGameDemo < demo_input.txt

REM Limpiar archivo temporal
del demo_input.txt

pause