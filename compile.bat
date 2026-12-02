@echo off
:: Скрипт компиляции проекта под Windows
:: Поддерживает MinGW (g++) и MSVC (cl.exe)

:: Переходим в папку скрипта (чтобы пути были относительными)
cd /d "%~dp0"

:: Проверяем наличие компилятора g++ (MinGW)
where g++ >nul 2>&1
if %errorlevel% equ 0 (
    echo [INFO] Найден MinGW g++ — компилируем через g++...
    g++ -g -std=c++17 -I. main.cpp Homeworks-S1\HW1-V8-S1.cpp Homeworks-S1\HW2-V8-S1.cpp Homeworks-S1\HW3-V8-S1.cpp Homeworks-S1\maxim.cpp Homeworks-S2\HW1-V8-S2.cpp Labs-S1\LB1-V8-S1.cpp Labs-S1\LB2-V8-S1.cpp Labs-S1\LB3-V8-S1.cpp Labs-S1\LB4-V8-S1.cpp Labs-S2\LB1-V8-S2.cpp Labs-S2\LB2-V8-S2.cpp Labs-S2\LB3-V8-S2.cpp Labs-S2\LB4-V8-S2.cpp RK-S1\RK1-S1.cpp RK-S1\RK2-S1.cpp RK-S1\RK3-S1.cpp RK-S2\RK1-S2.cpp RK-S2\RK2-S2.cpp -o outDebug.exe
    if %errorlevel% equ 0 (
        echo [OK] Сборка завершена: outDebug.exe
    ) else (
        echo [ERROR] Ошибка компиляции g++
        pause
        exit /b 1
    )
    goto :end
)

:: cl.exe не найден в PATH — пробуем через vcvarsall.bat (Visual Studio 2022 / версия 18)
set "VSVARS=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat"
if exist "%VSVARS%" (
    echo [INFO] Настройка окружения MSVC через %VSVARS%...
    call "%VSVARS%" x64
    if not exist "obj\" mkdir "obj\"
    echo [INFO] Компилируем через cl.exe...
    cl /EHsc /std:c++17 /I. /Foobj\ main.cpp Homeworks-S1\HW1-V8-S1.cpp Homeworks-S1\HW2-V8-S1.cpp Homeworks-S1\HW3-V8-S1.cpp Homeworks-S1\maxim.cpp Homeworks-S2\HW1-V8-S2.cpp Labs-S1\LB1-V8-S1.cpp Labs-S1\LB2-V8-S1.cpp Labs-S1\LB3-V8-S1.cpp Labs-S1\LB4-V8-S1.cpp Labs-S2\LB1-V8-S2.cpp Labs-S2\LB2-V8-S2.cpp Labs-S2\LB3-V8-S2.cpp Labs-S2\LB4-V8-S2.cpp RK-S1\RK1-S1.cpp RK-S1\RK2-S1.cpp RK-S1\RK3-S1.cpp RK-S2\RK1-S2.cpp RK-S2\RK2-S2.cpp /Fe:outDebug.exe
    if exist "outDebug.exe" (
        echo [OK] Сборка завершена: outDebug.exe
    ) else (
        echo [ERROR] Ошибка компиляции cl.exe — outDebug.exe не создан
        pause
        exit /b 1
    )
    goto :end
)

:: g++ не найден, cl.exe не найден, vcvarsall не найден
echo [ERROR] C++ компилятор не найден.
echo Установите MinGW (g++) или Visual Studio Build Tools и добавьте их в PATH.
pause
exit /b 1

:end
pause