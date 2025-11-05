@echo off
setlocal enabledelayedexpansion

echo Testing Battle Scene Game portable package...
echo.

:: Create test directory
set "TEST_DIR=%TEMP%\battle-scene-test"
echo Creating test directory at: %TEST_DIR%
if exist "%TEST_DIR%" rd /s /q "%TEST_DIR%"
mkdir "%TEST_DIR%"

:: Copy and extract the game
echo Copying and extracting game package...
copy "BattleSceneGame.zip" "%TEST_DIR%\"
cd "%TEST_DIR%"
powershell -Command "Expand-Archive -Path BattleSceneGame.zip -DestinationPath ."

:: Verify files
echo.
echo Verifying package contents...
if exist "run-game.bat" (
    echo [√] Launch script found
) else (
    echo [X] Launch script missing
)

if exist "battle-scene-game-1.0-SNAPSHOT.jar" (
    echo [√] Game JAR found
) else (
    echo [X] Game JAR missing
)

if exist "jdk\bin\java.exe" (
    echo [√] Java runtime found
) else (
    echo [X] Java runtime missing
)

echo.
echo Would you like to launch the game? (Y/N)
set /p LAUNCH=
if /i "%LAUNCH%"=="Y" (
    echo.
    echo Launching game...
    call run-game.bat
)

cd ..
echo.
echo Test complete. The game files are in: %TEST_DIR%
echo You can run the game anytime by running run-game.bat in that directory.
echo.
pause