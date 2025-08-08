@echo off

SET options= -Zi -EHa -DDEBUG_BUILD=1
if "%~1"=="release" (SET options=-O2 -EHsc -DRELEASE_BUILD=1)

cl %options% main.c /Fe:Nocheckin.exe 

