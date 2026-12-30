@echo off
setlocal
cd /d "%~dp0"

if "%DEVKITPRO%"=="" set "DEVKITPRO=C:\devkitPro"
if "%DEVKITARM%"=="" set "DEVKITARM=%DEVKITPRO%\devkitARM"

where make >nul 2>nul
if errorlevel 1 (
  echo ERROR: make no esta disponible. Abre MSYS2/devkitPro.
  exit /b 1
)

set "NUBS_ORIGINAL_ASSETS=%~dp0..\02_EXTRACTED\apk\assets"
if not exist "%NUBS_ORIGINAL_ASSETS%\animations" (
  echo ERROR: no se encontraron recursos locales en:
  echo %NUBS_ORIGINAL_ASSETS%
  echo Extrae localmente el APK autorizado. No copies esos recursos al repositorio.
  exit /b 1
)

py convert.py "%NUBS_ORIGINAL_ASSETS%" romfs > convert.log 2>&1
if errorlevel 1 (
  echo ERROR: conversion fallida. Revisa convert.log
  exit /b 1
)

make -B > build.log 2>&1
if errorlevel 1 (
  echo ERROR: compilacion fallida. Revisa build.log
  exit /b 1
)

if exist nubs.3dsx (
  echo COMPILADO: %CD%\nubs.3dsx
) else (
  echo ERROR: no se genero nubs.3dsx
  exit /b 1
)
endlocal
