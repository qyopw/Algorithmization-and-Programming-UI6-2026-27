cmake_minimum_required(VERSION 3.10)
project(AandP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# Собираем все .cpp из корня и подпапок с заданиями
file(GLOB SOURCES
    "*.cpp"
    "Homeworks-S1/*.cpp"
    "Homeworks-S2/*.cpp"
    "Labs-S1/*.cpp"
    "Labs-S2/*.cpp"
    "RK-S1/*.cpp"
    "RK-S2/*.cpp"
)

add_executable(AandP ${SOURCES})

# Заголовочник Header.h лежит в корне проекта
target_include_directories(AandP PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Предупреждения для GCC/Clang
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(AandP PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Вывод исполняемого файла в корень проекта (рядом с исходниками)
set_target_properties(AandP PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)