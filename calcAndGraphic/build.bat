@echo off
if not exist bin mkdir bin
windres -c 65001 -I. resource.rc -O coff -o bin/resource.o
g++ -std=c++17 -municode -mwindows -I. -IAnalysis -IViewer *.cpp Analysis/*.cpp Viewer/*.cpp bin/resource.o -o bin/IncludeHierarchy.exe -lgdi32 -luser32 -lcomdlg32