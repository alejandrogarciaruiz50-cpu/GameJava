@echo off
setlocal enabledelayedexpansion

echo Testing Battle Scene Game in a clean environment...
echo.

:: Create test directory on desktop
set "TEST_DIR=%USERPROFILE%\Desktop\GameTest"
echo Creating test environment at: %TEST_DIR%
if exist "%TEST_DIR%" rd /s /q "%TEST_DIR%"
mkdir "%TEST_DIR%"

:: Copy and extract game
echo Copying and extracting game package...
copy "BattleSceneGame.zip" "%TEST_DIR%\"
cd "%TEST_DIR%"
powershell -Command "Expand-Archive -Path 'BattleSceneGame.zip' -DestinationPath '.'"

:: Check Java version
echo.
echo Java version information:
java -version

echo.
echo Files in game directory:
dir

echo.
echo Would you like to launch the game? (Y/N)
set /p LAUNCH=
if /i "%LAUNCH%"=="Y" (
    echo.
    echo Launching game...
    call BattleSceneGame.bat
)

cd ..
echo.
echo Test complete! The game is installed at: %TEST_DIR%
echo You can run the game anytime by running BattleSceneGame.bat in that directory.
echo.
pause