#!/bin/bash
# Скрипт для инициализации git submodules и подготовки зависимостей

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

echo "Initializing git submodules..."

# Инициализировать и обновить git submodules
cd "$PROJECT_ROOT"
git submodule update --init --recursive

echo "Submodules initialized successfully!"

# Создать симлинки для PHP-CPP (phpcpp.h использует #include <phpcpp/...>)
if [ -d "$PROJECT_ROOT/php-cpp/include" ] && [ ! -d "$PROJECT_ROOT/php-cpp/include/phpcpp" ]; then
    echo "Creating phpcpp subdirectory with symlinks..."
    mkdir -p "$PROJECT_ROOT/php-cpp/include/phpcpp"
    cd "$PROJECT_ROOT/php-cpp/include"
    
    # Создать симлинки для всех файлов, которые используются в phpcpp.h
    for f in $(grep -oE "phpcpp/[^>]+" "$PROJECT_ROOT/php-cpp/phpcpp.h" 2>/dev/null | sed 's|phpcpp/||' | sort -u); do
        if [ -f "$f" ]; then
            ln -sf "../$f" "phpcpp/$f" 2>/dev/null || cp "$f" "phpcpp/$f"
        fi
    done
    echo "PHP-CPP symlinks created!"
fi

# Опционально: собрать libgeodesk если нужно
if [ -d "$PROJECT_ROOT/libgeodesk" ] && [ ! -f "$PROJECT_ROOT/libgeodesk/build/libgeodesk.a" ] && [ ! -f "$PROJECT_ROOT/libgeodesk/build/libgeodesk.so" ]; then
    echo "Building libgeodesk..."
    cd "$PROJECT_ROOT/libgeodesk"
    mkdir -p build
    cd build
    cmake .. -DCMAKE_BUILD_TYPE=Release
    make -j$(nproc || echo 4)
    echo "libgeodesk built successfully!"
fi

