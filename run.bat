@echo off
g++ main.cpp src/*.cpp -Iinclude -o main
if %errorlevel% neq 0 exit /b
main.exe