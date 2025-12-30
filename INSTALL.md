# Инструкция по установке и включению расширения

## Шаг 1: Сборка расширения

Сначала соберите расширение (см. BUILD.md):

```bash
cd php-libgeodesk
mkdir build && cd build
cmake ..
make -j$(nproc)
sudo make install
```

Команда `make install` скопирует файл `libgeodesk.so` в директорию расширений PHP.

## Шаг 2: Определение пути к расширениям PHP

Узнайте, где PHP ищет расширения:

```bash
php-config --extension-dir
```

Обычно это:
- Linux: `/usr/lib/php/YYYYMMDD/` или `/usr/lib/php/extensions/no-debug-non-zts-XXXXXX/`
- macOS (Homebrew): `/usr/local/lib/php/pecl/YYYYMMDD/` или `/opt/homebrew/lib/php/pecl/YYYYMMDD/`
- Windows: `C:\php\ext\`

## Шаг 3: Включение расширения

### Вариант 1: Прямое редактирование php.ini (рекомендуется для тестирования)

1. Найдите файл `php.ini`:
   ```bash
   php --ini
   ```
   
   Обычно это:
   - Linux: `/etc/php/8.x/cli/php.ini` (CLI) или `/etc/php/8.x/apache2/php.ini` (Apache)
   - macOS: `/usr/local/etc/php/8.x/php.ini` или `/opt/homebrew/etc/php/8.x/php.ini`
   - Windows: `C:\php\php.ini`

2. Откройте файл в редакторе:
   ```bash
   sudo nano /etc/php/8.2/cli/php.ini
   ```

3. Найдите секцию `[Extension]` или добавьте в конец файла:
   ```ini
   extension=libgeodesk.so
   ```

4. Сохраните файл и перезапустите веб-сервер (если используется):
   ```bash
   sudo systemctl restart apache2
   # или
   sudo systemctl restart php-fpm
   ```

### Вариант 2: Отдельный ini файл (рекомендуется для Linux с Debian/Ubuntu)

1. Создайте файл конфигурации:
   ```bash
   sudo nano /etc/php/8.2/mods-available/libgeodesk.ini
   ```

2. Добавьте содержимое:
   ```ini
   ; Configuration for libgeodesk extension
   extension=libgeodesk.so
   ```

3. Включите модуль для CLI:
   ```bash
   sudo phpenmod -v 8.2 -s cli libgeodesk
   ```

4. Включите модуль для веб-сервера (Apache/FPM):
   ```bash
   sudo phpenmod -v 8.2 -s fpm libgeodesk
   # или для Apache
   sudo phpenmod -v 8.2 -s apache2 libgeodesk
   ```

5. Перезапустите веб-сервер:
   ```bash
   sudo systemctl restart php8.2-fpm
   # или
   sudo systemctl restart apache2
   ```

### Вариант 3: macOS с Homebrew

1. Найдите директорию расширений:
   ```bash
   php-config --extension-dir
   ```

2. Убедитесь, что файл `libgeodesk.so` находится в этой директории:
   ```bash
   ls -la $(php-config --extension-dir) | grep libgeodesk
   ```

3. Если файла нет, скопируйте его вручную:
   ```bash
   sudo cp build/libgeodesk.so $(php-config --extension-dir)/
   ```

4. Создайте или отредактируйте `php.ini`:
   ```bash
   nano $(php-config --ini-path | grep "Loaded Configuration File" | awk '{print $5}')
   ```

5. Добавьте строку:
   ```ini
   extension=libgeodesk.so
   ```

### Вариант 4: Windows

1. Найдите директорию расширений:
   ```cmd
   php -i | findstr extension_dir
   ```

2. Скопируйте `libgeodesk.dll` в эту директорию (если не скопировался автоматически)

3. Откройте `php.ini` в блокноте:
   ```cmd
   notepad C:\php\php.ini
   ```

4. Найдите секцию `[Extension]` и добавьте:
   ```ini
   extension=libgeodesk.dll
   ```

5. Перезапустите веб-сервер (если используется)

## Шаг 4: Проверка установки

### Проверка загрузки модуля

```bash
php -m | grep libgeodesk
```

Должно вывести: `libgeodesk`

### Проверка информации о расширении

```bash
php --ri libgeodesk
```

Должно показать информацию о расширении.

### Тестовый скрипт

Создайте файл `test.php`:

```php
<?php
if (extension_loaded('libgeodesk')) {
    echo "✓ Расширение libgeodesk загружено успешно!\n";
    
    // Проверка доступности классов
    if (class_exists('Zitsky\GeoDesk\Features')) {
        echo "✓ Класс Zitsky\\GeoDesk\\Features доступен\n";
    }
    if (class_exists('Zitsky\GeoDesk\Query')) {
        echo "✓ Класс Zitsky\\GeoDesk\\Query доступен\n";
    }
    if (class_exists('Zitsky\GeoDesk\Feature')) {
        echo "✓ Класс Zitsky\\GeoDesk\\Feature доступен\n";
    }
    if (class_exists('Zitsky\GeoDesk\Relation')) {
        echo "✓ Класс Zitsky\\GeoDesk\\Relation доступен\n";
    }
} else {
    echo "✗ Расширение libgeodesk НЕ загружено!\n";
    exit(1);
}
```

Запустите:
```bash
php test.php
```

## Решение проблем

### Ошибка: "Unable to load dynamic library 'libgeodesk.so'"

**Причина:** PHP не может найти файл расширения или отсутствуют зависимости.

**Решение:**
1. Проверьте путь к расширению:
   ```bash
   php-config --extension-dir
   ```

2. Убедитесь, что файл существует:
   ```bash
   ls -la $(php-config --extension-dir)/libgeodesk.so
   ```

3. Проверьте зависимости:
   ```bash
   ldd $(php-config --extension-dir)/libgeodesk.so
   ```

4. Если файл не найден, скопируйте его вручную:
   ```bash
   sudo cp build/libgeodesk.so $(php-config --extension-dir)/
   ```

### Ошибка: "Class 'Zitsky\GeoDesk\Features' not found"

**Причина:** Расширение загружено, но классы не зарегистрированы.

**Решение:**
1. Проверьте версию PHP (должна быть 8.0+):
   ```bash
   php -v
   ```

2. Проверьте логи PHP:
   ```bash
   tail -f /var/log/php_errors.log
   ```

3. Пересоберите расширение с отладочной информацией:
   ```bash
   cd build
   cmake -DCMAKE_BUILD_TYPE=Debug ..
   make clean && make
   ```

### Ошибка: "undefined symbol"

**Причина:** Отсутствуют зависимости библиотеки libgeodesk.

**Решение:**
1. Убедитесь, что libgeodesk собран и установлен
2. Проверьте переменную окружения `LD_LIBRARY_PATH`:
   ```bash
   export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH
   ```

### Расширение не загружается в веб-сервере, но работает в CLI

**Причина:** Разные конфигурационные файлы для CLI и веб-сервера.

**Решение:**
1. Найдите конфигурацию для веб-сервера:
   ```bash
   php -i | grep "Loaded Configuration File"
   ```

2. Добавьте расширение в соответствующий `php.ini`

3. Перезапустите веб-сервер

## Проверка для разных SAPI

### CLI (Command Line Interface)
```bash
php -m | grep libgeodesk
```

### Apache
```bash
php -m | grep libgeodesk  # если используется mod_php
# или создайте test.php и откройте в браузере
```

### PHP-FPM
```bash
sudo systemctl restart php8.2-fpm
php -m | grep libgeodesk
```

### Nginx + PHP-FPM
После включения расширения перезапустите PHP-FPM:
```bash
sudo systemctl restart php8.2-fpm
```

## Дополнительная информация

- Путь к `php.ini`: `php --ini`
- Директория расширений: `php-config --extension-dir`
- Загруженные модули: `php -m`
- Информация о PHP: `php -i`
- Информация о расширении: `php --ri libgeodesk`

