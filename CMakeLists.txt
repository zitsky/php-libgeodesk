cmake_minimum_required(VERSION 3.14)
project(php-libgeodesk)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Найти PHP
find_package(PkgConfig REQUIRED)
pkg_check_modules(PHP REQUIRED php)

# Получить PHP include директорию
execute_process(
    COMMAND php-config --includes
    OUTPUT_VARIABLE PHP_INCLUDES
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

# Получить PHP extension директорию
execute_process(
    COMMAND php-config --extension-dir
    OUTPUT_VARIABLE PHP_EXTENSION_DIR
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

# Использовать git submodules для зависимостей
# Убедитесь, что submodules инициализированы: git submodule update --init --recursive

# Путь к libgeodesk (git submodule)
set(GEODESK_DIR "${CMAKE_SOURCE_DIR}/libgeodesk")
if(NOT EXISTS "${GEODESK_DIR}/include/geodesk/geodesk.h")
    message(FATAL_ERROR "libgeodesk submodule not found. Please run: git submodule update --init --recursive")
endif()

# Путь к PHP-CPP (git submodule)
set(PHP_CPP_DIR "${CMAKE_SOURCE_DIR}/php-cpp")
if(NOT EXISTS "${PHP_CPP_DIR}/include/phpcpp.h")
    message(FATAL_ERROR "PHP-CPP submodule not found. Please run: git submodule update --init --recursive")
endif()

# Собрать libgeodesk если нужно
if(NOT TARGET geodesk)
    add_subdirectory(${GEODESK_DIR} ${CMAKE_BINARY_DIR}/geodesk EXCLUDE_FROM_ALL)
endif()

# Исходные файлы
set(SOURCES
    src/geodesk_extension.cpp
    src/Features.cpp
    src/Feature.cpp
    src/Relation.cpp
    src/Query.cpp
)

# Создать shared library
add_library(libgeodesk MODULE ${SOURCES})

# Включить директории
target_include_directories(libgeodesk PRIVATE
    ${PHP_INCLUDES}
    ${PHP_CPP_DIR}/include
    ${GEODESK_DIR}/include
    src
)

# Связать библиотеки
target_link_libraries(libgeodesk PRIVATE
    geodesk
    ${PHP_LIBRARIES}
)

# Установка
install(TARGETS libgeodesk DESTINATION ${PHP_EXTENSION_DIR})

# Установить имя модуля
set_target_properties(libgeodesk PROPERTIES
    PREFIX ""
    OUTPUT_NAME "libgeodesk"
)

