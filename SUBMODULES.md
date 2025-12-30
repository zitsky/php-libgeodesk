# Git Submodules

Этот проект использует git submodules для управления зависимостями:

- **php-cpp** - PHP-CPP библиотека для создания PHP расширений
- **libgeodesk** - C++ библиотека для работы с геоданными OpenStreetMap

## Инициализация submodules

При первом клонировании репозитория:

```bash
git clone --recursive https://github.com/yourusername/php-libgeodesk.git
```

Или если репозиторий уже клонирован:

```bash
git submodule update --init --recursive
```

## Обновление submodules

Чтобы обновить submodules до последних версий:

```bash
git submodule update --remote
```

## Работа с submodules

### Переключение на конкретную версию

```bash
cd php-cpp
git checkout v2023.5.0
cd ..

cd libgeodesk
git checkout main
cd ..
```

### Коммит изменений в submodule

Если вы внесли изменения в submodule:

```bash
cd php-cpp  # или libgeodesk
git add .
git commit -m "Your changes"
git push
cd ..
```

Затем в основном репозитории:

```bash
git add php-cpp  # или libgeodesk
git commit -m "Update submodule to new version"
```

## Удаление submodules

Если нужно удалить submodule:

```bash
git submodule deinit -f php-cpp
git rm -f php-cpp
rm -rf .git/modules/php-cpp
```

## Проблемы с submodules

### Submodule показывает как измененный после git pull

Это нормально, если submodule указывает на другую версию. Чтобы обновить:

```bash
git submodule update --init --recursive
```

### Submodule не обновляется

Проверьте, что submodule правильно настроен в `.gitmodules`:

```bash
cat .gitmodules
```

Затем обновите:

```bash
git submodule sync
git submodule update --init --recursive
```

