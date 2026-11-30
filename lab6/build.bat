@echo off
if not exist bin mkdir bin
g++ -std=c++17 -municode -mwindows -Icommon object2/*.cpp common/*.cpp -o bin/Object2.exe -lgdi32 -luser32
g++ -std=c++17 -municode -mwindows -Icommon object3/*.cpp common/*.cpp -o bin/Object3.exe -lgdi32 -luser32
g++ -std=c++17 -municode -mwindows -Icommon main/*.cpp common/*.cpp -o bin/Lab6.exe -lgdi32 -luser32 -lcomctl32