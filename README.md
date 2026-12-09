# Algorithmization and Programming (UI6, 2026–2027)

Учебный проект по курсу «Алгоритмизация и программирование». Вариант № 8.

## О проекте

В репозитории собраны решения домашних заданий, лабораторных и рубежных контрольных за 1-й и 2-й семестры.  
Программа — консольное меню, через которое выбирается семестр и номер задания.

Входные данные для задач берутся из текстовых файлов (например, `input-hw1.txt`), что позволяет проверять разные наборы данных без перезапуска.

## Структура репозитория

```
Algorithmization-and-Programming-UI6-2026-27/
├── main.cpp              # Точка входа и главное меню
├── Header.h              # Общий заголовочник (объявления + подключаемые библиотеки)
├── CMakeLists.txt        # Файл сборки проекта (CMake)
├── compile.bat           # Сборка под Windows (g++ / cl.exe)
├── compile.sh            # Сборка под macOS / Linux (clang++ / g++)
├── .gitignore            # Список исключённых из репозитория файлов
├── README.md             # Файл который вы сейчас читаете
├── Input-Main.txt        # Содержит номер семестра и код выполняемой работы
└── .vscode/              # Конфигурация VS Code (задачи и отладка)
```

## Требования

Для сборки и запуска необходим C++ компилятор с поддержкой C++17:

| ОС | Компилятор | Как установить |
|----|-----------|----------------|
| Windows | MinGW (g++) или MSVC (cl.exe) | [MinGW-w64](https://www.mingw-w64.org/) или [Visual Studio Build Tools](https://visualstudio.microsoft.com/ru/downloads/#build-tools-for-visual-studio-2022) |
| macOS | clang++ | `xcode-select --install` |
| Linux | g++ или clang++ | `sudo apt install g++` (или clang) |

Также рекомендуется [CMake](https://cmake.org/download/) версии 3.10 или новее.

# Сборка и запуск

### Через скрипты 

**Windows:**
```cmd
compile.bat
AandP.exe
```

**macOS / Linux:**
```bash
chmod +x compile.sh
./compile.sh
./AandP
```

### Через CMake 

```bash
# Создать папку для сборки и перейти в неё
mkdir build && cd build

# Сгенерировать файлы сборки
cmake ..

# Собрать проект
cmake --build .

# Запустить
./AandP          # Linux / macOS
.\AandP.exe      # Windows
```

### Через VS Code

Откройте папку проекта в VS Code. Расширение **C/C++** (Microsoft) предложит настроить компилятор.  
Затем можно собрать и запустить через меню **Run → Start Debugging** (`F5`) или задачу «Build project».

## Как внести вклад 

1. Сделайте форк репозитория со своим вариантом.
2. Создайте новую ветку (`git checkout -b feature/your-feature`).
3. Внесите изменения.
4. Убедитесь, что проект успешно собирается.
5. Создайте Pull Request.

Подробнее — в [CONTRIBUTING.md](CONTRIBUTING.md).