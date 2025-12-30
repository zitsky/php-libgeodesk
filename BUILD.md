# Инструкция по сборке

## Требования

### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    pkg-config \
    php-dev \
    php8.0-dev \
    libphpcpp-dev
```

### macOS
```bash
# Установить Homebrew если еще не установлен
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Установить зависимости
brew install cmake pkg-config php
```

### Windows
- Установить Visual Studio 2019 или новее с компонентами C++
- Установить CMake
- Установить PHP 8.0+ с заголовочными файлами
- Установить Git для Windows

## Сборка

### Linux/macOS

```bash
# Клонировать репозиторий
git clone https://github.com/yourusername/php-libgeodesk.git
cd php-libgeodesk

# Создать директорию сборки
mkdir build && cd build

# Настроить CMake
cmake ..

# Собрать (замените $(nproc) на количество ядер процессора)
make -j$(nproc)

# Установить расширение
sudo make install
```

### Windows

```cmd
# Открыть Developer Command Prompt for VS
cd php-libgeodesk
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release
```

## Проверка установки

```bash
php -m | grep libgeodesk
php --ri libgeodesk
```

## Отладка

Если сборка не удается, проверьте:

1. Версию PHP: `php -v` (должна быть 8.0+)
2. Наличие заголовочных файлов PHP: `php-config --includes`
3. Версию CMake: `cmake --version` (должна быть 3.14+)
4. Версию компилятора C++: `g++ --version` или `clang++ --version`

## Решение проблем

### Ошибка: "Cannot find PHP-CPP"
Убедитесь, что PHP-CPP загружается через FetchContent в CMakeLists.txt. Если проблема сохраняется, установите PHP-CPP вручную.

### Ошибка: "Cannot find libgeodesk"
Убедитесь, что libgeodesk загружается через FetchContent. Проверьте доступность репозитория GitHub.

### Ошибка компиляции C++20
Убедитесь, что используете компилятор с поддержкой C++20:
- GCC 10+
- Clang 10+
- MSVC 2019+

