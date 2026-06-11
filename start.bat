@echo off
:: Wymuszenie poprawnej ścieżki do kompilatora MSYS2
set PATH=C:\msys64\ucrt64\bin;%PATH%

echo Kompilacja gry w toku...
g++ -Wall -std=c++17 main.cpp Game.cpp Player.cpp -o main.exe

if exist main.exe (
    echo Kompilacja udana! Odpalam gre...
    timeout /t 1 >nul
    cls
    main.exe
) else (
    echo.
    echo [BLAD] Nie udalo sie utworzyc pliku main.exe.
    echo Sprawdz, czy poprawnie zainstalowales MSYS2.
    echo.
    pause
)