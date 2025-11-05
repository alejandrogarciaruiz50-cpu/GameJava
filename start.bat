@echo off
setlocal enabledelayedexpansion

:: Determinar la mejor versión de Java disponible
for %%v in (21 17 11) do (
    for %%p in (
        "C:\Program Files\Eclipse Adoptium\jdk-%%v"
        "C:\Program Files\Java\jdk-%%v"
    ) do (
        if exist "%%~p\bin\java.exe" (
            set "JAVA_HOME=%%~p"
            goto :found_java
        )
    )
)

echo No se encontró una versión compatible de Java
exit /b 1

:found_java
set "PATH=%JAVA_HOME%\bin;%PATH%"

:: Compilar y ejecutar
call mvn clean package
if errorlevel 1 exit /b 1

:: Ejecutar el juego
java --module-path "target/libs" --add-modules javafx.controls,javafx.fxml,javafx.graphics,javafx.media,javafx.base --enable-preview -jar target/battle-scene-game-1.0-SNAPSHOT.jar