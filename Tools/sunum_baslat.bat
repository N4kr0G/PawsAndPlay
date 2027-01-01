@echo off
rem Sunum: mama makinesi koprusunu ve paketlenmis oyunu baslatir. Once Arduino'yu USB'ye takin.
rem "sunum_baslat.bat simulasyon" makine olmadan, simulasyon modunda acar.
setlocal
set "OYUN=%USERPROFILE%\Documents\PawsAndPlay_Build\Windows\PawsAndPlay.exe"
set "AYAR=%LOCALAPPDATA%\PawsAndPlay\Saved\Config\Windows"
set "ADRES=http://127.0.0.1:8099"
if /i "%~1"=="simulasyon" set "ADRES="

if not exist "%OYUN%" (
  echo Oyun bulunamadi: %OYUN%
  pause
  exit /b 1
)
if not exist "%AYAR%" mkdir "%AYAR%"
> "%AYAR%\Game.ini" echo [/Script/PawsAndPlay.PawsGameMode]
>> "%AYAR%\Game.ini" echo FeederUrl="%ADRES%"
>> "%AYAR%\Game.ini" echo FeederKey=test

if defined ADRES (
  start "Mama makinesi - KAPATMAYIN" cmd /k python "%~dp0arduino_bridge.py"
  ping -n 5 127.0.0.1 >nul
)
rem OYUN_SECENEK: test icin istege bagli oyun secenekleri (or. -skipmenu -demofeed=15)
start "" "%OYUN%" %OYUN_SECENEK%
