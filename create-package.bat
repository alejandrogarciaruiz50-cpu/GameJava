@echo off
setlocal enabledelayedexpansion

:: Clean previous files
echo Cleaning previous builds...
rd /s /q "dist" 2>nul
del /f /q "BattleSceneGame.zip" 2>nul

:: Build the project
echo Building project with Maven...
call mvn clean package

:: Create distribution directory
echo Creating distribution structure...
mkdir dist
mkdir "dist\libs"

:: Copy the main JAR
echo Copying game files...
copy "target\battle-scene-game-1.0-SNAPSHOT.jar" "dist\"

:: Create launcher script with JavaFX configuration
echo Creating launcher script...
(
    echo @echo off
    echo setlocal
    echo echo Starting Battle Scene Game...
    echo echo.
    echo java --module-path libs --add-modules javafx.controls,javafx.fxml,javafx.graphics,javafx.media,javafx.base --enable-preview -jar battle-scene-game-1.0-SNAPSHOT.jar
    echo if errorlevel 1 ^(
    echo     echo.
    echo     echo Error: Could not start the game. Please make sure Java 21 or later is installed.
    echo     echo You can download it from: https://adoptium.net/temurin/releases/?version=21
    echo ^)
    echo pause
) > "dist\BattleSceneGame.bat"

:: Extract JavaFX modules from the fat JAR
echo Extracting JavaFX modules...
cd dist
mkdir temp
cd temp
jar xf ..\battle-scene-game-1.0-SNAPSHOT.jar
xcopy /s /e /y "javafx*" "..\libs\"
cd ..
rd /s /q temp
cd ..

:: Create README
echo Creating documentation...
(
    echo Battle Scene Game
    echo =================
    echo.
    echo Requirements:
    echo - Java 21 or later installed on your system
    echo.
    echo To run the game:
    echo 1. Extract this ZIP file to any location
    echo 2. Double-click on BattleSceneGame.bat
    echo.
    echo If you have any issues:
    echo 1. Make sure Java 21 or later is installed
    echo 2. Make sure java.exe is in your system PATH
    echo 3. You can download Java 21 from: https://adoptium.net/temurin/releases/?version=21
) > "dist\README.txt"

:: Create ZIP file
echo Creating ZIP package...
powershell -Command "Compress-Archive -Path 'dist\*' -DestinationPath 'BattleSceneGame.zip' -Force"

:: Clean up
rd /s /q "dist"

echo.
echo Package created successfully!
echo File: BattleSceneGame.zip
echo.
echo To test the package:
echo 1. Extract BattleSceneGame.zip to any location
echo 2. Run BattleSceneGame.bat
echo.
pause