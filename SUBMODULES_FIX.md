# Решение проблемы с PHP-CPP submodule

## Проблема
PHP-CPP не загружался в папку `php-cpp` при выполнении `git submodule update --init --recursive`.

## Решение

### 1. Исправлен .gitmodules
Изменил `tag = v2.4.13` на `branch = master`, так как git submodules не поддерживают теги напрямую.

### 2. Добавлен submodule с флагом --force
```bash
git submodule add -f -b master https://github.com/CopernicaMarketingSoftware/PHP-CPP.git php-cpp
```

### 3. Исправлен config.m4
Обновлены пути поиска `phpcpp.h`:
- В PHP-CPP файл `phpcpp.h` находится в **корне** репозитория, а не в `include/`
- Добавлен поиск в корне: `"$srcdir/php-cpp"`

### 4. Структура PHP-CPP
```
php-cpp/
  ├── phpcpp.h          ← главный заголовочный файл (в корне!)
  ├── include/          ← дополнительные заголовки
  ├── zend/             ← Zend API обертки
  └── ...
```

## Проверка

После инициализации submodule проверьте:
```bash
ls php-cpp/phpcpp.h
```

Должен существовать файл `php-cpp/phpcpp.h`.

## Для новых клонов репозитория

```bash
git clone --recursive <url>
# или
git clone <url>
cd php-libgeodesk
git submodule update --init --recursive
```

