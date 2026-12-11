start /b /w gcc .\src\*.c -lpdcurses -lm -I.\include\ -o test
@echo off
if %errorlevel% == 0 (
	Del rogue.exe
	ren test.exe rogue.exe
	rogue.exe
) else (
	pause
)
