@echo off
echo Compilando Ta-Te-Ti...
g++ -o tateti.exe tateti.cpp -I"C:\raylib\raylib\src" -L"C:\raylib\raylib\src" -lraylib -lopengl32 -lgdi32 -lwinmm

if %errorlevel% == 0 (
    echo ¡Compilación exitosa!
) else (
    echo ERROR: La compilación falló
    pause
)
