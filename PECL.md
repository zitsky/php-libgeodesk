# Установка через PECL

Это расширение можно установить через PECL (PHP Extension Community Library).

## Предварительные требования

1. Установите инструменты разработки PHP:
   ```bash
   sudo apt-get install php-dev php-pear build-essential cmake git
   ```

2. Убедитесь, что у вас установлен C++20 компилятор:
   ```bash
   g++ --version  # должен быть 10+
   ```

## Установка из исходников

### Способ 1: Установка из Git репозитория

```bash
# Клонировать репозиторий
git clone https://github.com/yourusername/php-libgeodesk.git
cd php-libgeodesk

# Инициализировать git submodules
git submodule update --init --recursive

# Или использовать скрипт (который делает то же самое)
bash scripts/prepare-deps.sh

# Инициализировать расширение
phpize

# Настроить сборку
./configure --enable-libgeodesk

# Собрать
make -j$(nproc)

# Установить
sudo make install

# Включить расширение в php.ini
echo "extension=libgeodesk.so" | sudo tee /etc/php/8.2/mods-available/libgeodesk.ini
sudo phpenmod libgeodesk
```

### Способ 2: Установка через pecl install (после публикации в PECL)

```bash
sudo pecl install libgeodesk
```

После установки добавьте в `php.ini`:
```ini
extension=libgeodesk.so
```

## Подготовка зависимостей вручную

Если скрипт `prepare-deps.sh` не работает, подготовьте зависимости вручную:

### PHP-CPP

```bash
cd /tmp
git clone --depth 1 --branch v2023.5.0 https://github.com/CopernicaMarketingSoftware/PHP-CPP.git
# Скопируйте include директорию в проект
cp -r PHP-CPP/include /path/to/php-libgeodesk/php-cpp/
```

### libgeodesk

```bash
cd /tmp
git clone --depth 1 --branch main https://github.com/clarisma/libgeodesk.git
cd libgeodesk
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
# Скопируйте include и библиотеки в проект
cp -r ../include /path/to/php-libgeodesk/libgeodesk/
cp libgeodesk.a /path/to/php-libgeodesk/libgeodesk/lib/
```

## Настройка config.m4

Если зависимости находятся в нестандартных местах, отредактируйте `config.m4`:

```m4
# Указать путь к PHP-CPP
PHP_ADD_INCLUDE(/usr/local/include/phpcpp)

# Указать путь к libgeodesk
PHP_ADD_INCLUDE(/usr/local/include/geodesk)
PHP_ADD_LIBRARY_WITH_PATH(geodesk, /usr/local/lib, LIBGEODESK_SHARED_LIBADD)
```

## Тестирование

После установки запустите тесты:

```bash
make test
```

Или вручную:

```bash
php tests/001.phpt
```

## Публикация в PECL

Для публикации расширения в официальном репозитории PECL:

1. Создайте учетную запись на https://pecl.php.net/
2. Подготовьте `package.xml` (уже включен в проект)
3. Запустите валидацию:
   ```bash
   pecl package
   ```
4. Отправьте пакет на ревью через веб-интерфейс PECL

## Решение проблем

### Ошибка: "Cannot find php-cpp.h"

Убедитесь, что PHP-CPP загружен:
```bash
bash scripts/prepare-deps.sh
```

Или укажите путь вручную в `config.m4`.

### Ошибка: "Cannot find geodesk.h"

Убедитесь, что libgeodesk загружен и собран:
```bash
bash scripts/prepare-deps.sh
```

### Ошибка компиляции C++20

Убедитесь, что используете компилятор с поддержкой C++20:
```bash
g++ --version  # должен быть GCC 10+
```

Если используете старую версию, обновите компилятор или измените стандарт в `config.m4` на `-std=c++17`.

### Ошибка линковки

Убедитесь, что библиотеки libgeodesk доступны. Добавьте путь к библиотекам в `config.m4`:
```m4
PHP_ADD_LIBRARY_WITH_PATH(geodesk, /path/to/libgeodesk/lib, LIBGEODESK_SHARED_LIBADD)
```

