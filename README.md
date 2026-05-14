# media_scanner

Утилита на C++17 для Linux. Периодически обходит указанный каталог, находит мультимедийные файлы (audio / video / images) и пишет JSON-отчёт в `<каталог>/.media_files`.

## Требования

- Linux
- CMake ≥ 3.10
- GCC ≥ 8 или Clang ≥ 7

## Сборка

```bash
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Запуск

```bash
./build/media_scanner
./build/media_scanner --path /tmp/data --interval 5
./build/media_scanner --help
```

## Опции

- `-p, --path PATH` — каталог для сканирования (по умолчанию `$HOME`)
- `-i, --interval SEC` — период в секундах (по умолчанию `10`)
- `-o, --output FILE` — путь к выходному файлу (по умолчанию `<PATH>/.media_files`)
- `-h, --help` — справка

Завершение — `Ctrl+C`