#!/usr/bin/env bash
# Скрипт компиляции проекта под macOS (clang++)

# Переходим в папку скрипта (чтобы пути были относительными)
cd "$(dirname "$0")"

# Проверяем наличие компилятора clang++
if command -v clang++ >/dev/null 2>&1; then
    echo "[INFO] Найден clang++ — компилируем через clang++..."
    clang++ -g -std=c++17 -I. \
        main.cpp \
        Homeworks-S1/HW1-V8-S1.cpp \
        Homeworks-S1/HW2-V8-S1.cpp \
        Homeworks-S1/HW3-V8-S1.cpp \
        Homeworks-S1/maxim.cpp \
        Labs-S1/LB1-V8-S1.cpp \
        Labs-S1/LB2-V8-S1.cpp \
        Labs-S1/LB3-V8-S1.cpp \
        Labs-S1/LB4-V8-S1.cpp \
        RK-S1/RK1-S1-V17.cpp \
        RK-S1/RK2-S1-V21.cpp \
        -o outDebug
    if [ $? -eq 0 ]; then
        echo "[OK] Сборка завершена: outDebug"
    else
        echo "[ERROR] Ошибка компиляции clang++"
        exit 1
    fi
else
    echo "[ERROR] C++ компилятор clang++ не найден."
    echo "Установите Xcode Command Line Tools: xcode-select --install"
    exit 1
fi
