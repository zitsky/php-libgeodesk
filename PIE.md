# Установка через PIE (PHP Installer for Extensions)

PIE - это современный инструмент для установки PHP расширений, разработанный командой PHP для замены устаревающего PECL.

## Предварительные требования

1. **PHP 8.1 или выше** (PIE требует PHP >= 8.1)
2. **Инструменты разработки:**
   ```bash
   # Ubuntu/Debian
   sudo apt-get install php-dev build-essential cmake git autoconf libtool pkg-config
   
   # macOS
   brew install php autoconf libtool pkg-config cmake
   
   # Fedora/RHEL
   sudo dnf install php-devel gcc gcc-c++ make cmake git autoconf libtool pkgconfig
   ```

3. **C++20 компилятор:**
   ```bash
   g++ --version  # должен быть 10+
   ```

## Установка PIE

### Способ 1: Скачать готовый PHAR

```bash
# Скачать последнюю версию
wget https://github.com/php/pie/releases/latest/download/pie.phar

# Сделать исполняемым
chmod +x pie.phar

# Переместить в PATH
sudo mv pie.phar /usr/local/bin/pie

# Проверить установку
pie --version
```

### Способ 2: Через Composer (если доступно)

```bash
composer global require php/pie
```

## Установка расширения libgeodesk

### Из Git репозитория

```bash
# Клонировать репозиторий
git clone https://github.com/yourusername/php-libgeodesk.git
cd php-libgeodesk

# Инициализировать git submodules
git submodule update --init --recursive

# Установить через PIE
pie install .
```

### Из удаленного репозитория (после публикации)

```bash
pie install libgeodesk/libgeodesk
```

## Что делает PIE

PIE автоматически:

1. ✅ Проверяет зависимости и требования
2. ✅ Инициализирует git submodules (если есть скрипт `prepare`)
3. ✅ Запускает `phpize` для подготовки расширения
4. ✅ Запускает `./configure` с правильными опциями
5. ✅ Компилирует расширение (`make`)
6. ✅ Устанавливает расширение (`make install`)
7. ✅ Добавляет `extension=libgeodesk.so` в `php.ini` или создает отдельный INI файл

## Проверка установки

После установки проверьте, что расширение загружено:

```bash
php -m | grep libgeodesk
php --ri libgeodesk
```

## Обновление расширения

```bash
# Обновить до последней версии
pie upgrade libgeodesk/libgeodesk

# Или из локальной директории
cd /path/to/php-libgeodesk
git pull
pie install .
```

## Удаление расширения

```bash
pie uninstall libgeodesk/libgeodesk
```

## Структура composer.json

Расширение использует файл `composer.json` для метаданных PIE (согласно [официальной документации](https://github.com/php/pie/blob/1.4.x/docs/extension-maintainers.md)):

```json
{
    "name": "libgeodesk/libgeodesk",
    "type": "php-ext",
    "require": {
        "php": ">=8.0"
    },
    "php-ext": {
        "extension-name": "libgeodesk",
        "configure-options": [
            {
                "name": "enable-libgeodesk",
                "description": "Enable libgeodesk support",
                "needs-value": false
            }
        ]
    },
    "scripts": {
        "prepare": "bash scripts/prepare-deps.sh"
    }
}
```

**Важные моменты:**
- `type` должен быть `php-ext` (для обычных расширений) или `php-ext-zend` (для Zend расширений)
- Секция `php-ext` содержит специфичные для расширения настройки
- `extension-name` указывает имя расширения (без префикса `ext-`)
- `configure-options` - массив опций для `./configure`
- Скрипт `prepare` автоматически запускается перед сборкой для подготовки зависимостей

## Подготовка зависимостей

PIE автоматически запускает скрипт `prepare` из `package.json`, который инициализирует git submodules:

```bash
bash scripts/prepare-deps.sh
```

Этот скрипт:
- Инициализирует git submodules (`php-cpp` и `libgeodesk`)
- Создает необходимые симлинки для заголовочных файлов PHP-CPP
- Опционально собирает libgeodesk (если требуется)

## Решение проблем

### Ошибка: "git submodules not found"

Убедитесь, что submodules инициализированы:

```bash
git submodule update --init --recursive
```

### Ошибка компиляции

Проверьте, что все зависимости установлены:

```bash
# Проверить наличие компилятора
g++ --version

# Проверить наличие инструментов сборки
phpize --version
autoconf --version
```

### Расширение не загружается

Проверьте конфигурацию PHP:

```bash
# Проверить, где находится php.ini
php --ini

# Проверить, что расширение установлено
ls -la $(php-config --extension-dir)/libgeodesk.so

# Проверить загруженные расширения
php -m | grep libgeodesk
```

## Дополнительная информация

- [Официальный репозиторий PIE](https://github.com/php/pie)
- [Документация PIE](https://github.com/php/pie#readme)
- [Миграция с PECL на PIE](https://github.com/php/pie/wiki/Migrating-from-PECL)

