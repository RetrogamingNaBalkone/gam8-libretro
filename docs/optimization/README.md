# Оптимизация ядра Gam8

Спецификации задач по снижению стоимости кадра и сохранения состояния. Каждая задача
описана в отдельном файле и выполняется независимым агентом. Видео и звук после любой
задачи должны совпадать с исходной версией побитово; единственное намеренное
изменение формата сохранения — в T2.

Исходные замеры (синтетическая программа, x64, `zig cc -O2`, 3000 кадров):

| Операция | Время |
| --- | --- |
| `machine_frame` (CPU, PSG, ресемплер, растеризация) | ~150 мкс на кадр |
| `psg_tick` за кадр | ~2 мкс |
| Перевод кадра в цвета с ghosting | ~9 мкс на кадр |
| `gamate_crc32` по состоянию 114 КБ | ~390 мкс |

## Задачи

| Файл | Задача | Нужны до начала | Риск |
| --- | --- | --- | --- |
| [T00-benchmark.md](T00-benchmark.md) | Замер производительности | — | низкий |
| [T01-crc32.md](T01-crc32.md) | Табличная CRC32 | T0 | низкий |
| [T02-state-format.md](T02-state-format.md) | Компактный формат состояния | T0; T3 в том же выпуске | средний |
| [T03-hidden-frames.md](T03-hidden-frames.md) | Пропуск вывода в скрытых кадрах | T0 | низкий |
| [T04-resampler-division.md](T04-resampler-division.md) | Ресемплер без 64-битного деления | T0 | низкий |
| [T05-batched-cpu.md](T05-batched-cpu.md) | Пакетное исполнение CPU | T6 | высокий |
| [T06-event-countdown.md](T06-event-countdown.md) | Счётчик до следующего события | T0 | средний |
| [T07-cart-context.md](T07-cart-context.md) | Самодостаточная машина (`cart_t`) | T0 | низкий |
| [T08-presentation.md](T08-presentation.md) | Вывод кадра и растеризация | T0, T3 | низкий |
| [T09-linked-slices.md](T09-linked-slices.md) | Связанный режим срезами (необязательно) | T5 | средний |
| [T10-build-flags.md](T10-build-flags.md) | Флаги сборки | T0, T5 | низкий |

Рекомендуемый порядок: T0 → T1 → T3 + T2 → T4 → T7 → T6 → T5 → T8 → T9 → T10.
Все задачи зависят от T0: он добавляет бенчмарк и скрипт `tests/compare_builds.py`,
которым проверяется побитовая точность.

## Общие требования ко всем задачам

Агент читает этот раздел, раздел «Локальное окружение» и `AGENTS.md` в корне
репозитория до начала работы.

1. **Эталон.** До изменений собрать фронтенд из текущего кода (`frontend-base.exe`) и
   подготовить рабочую копию коллекции — см. «Проверка побитовой точности».
2. **Побитовая точность.** После задачи `tests/compare_builds.py` не находит
   расхождений между `frontend-base.exe` и `frontend-new.exe` по всей коллекции и обеим
   ревизиям BIOS. Исключения перечислены в файле задачи.
3. **Модульные тесты.** `gam8_devices` и `gam8_presentation` проходят (команды — в
   «Локальном окружении»). Существующий тест меняется, только если задача явно меняет
   проверяемое поведение; такие изменения перечислены в файле задачи.
4. **Формат сохранения.** Все задачи, кроме T2, не меняют байты `retro_serialize`.
   Состояние, сохранённое до изменения, загружается после него и даёт те же следующие
   кадры.
5. **Замер.** Заявленное ускорение подтверждается бенчмарком из T0: медиана 5 прогонов
   на x64 и, если есть устройство, на ARMv7 или ARM64. Цифры «до» и «после» приводятся
   в описании коммита или PR.
6. **Сборка.** После пересборки ядра запускается `python tools/build_release.py`.
   Временные данные — в собственном подкаталоге `build/`, удаляемом при завершении;
   результаты — в `dist/<платформа>/`. Обе папки вне Git.
7. **Сгенерированный код.** `src/cpu_ops.inc` и `src/cpu_alu.inc` правятся только через
   `tools/generate_cpu.py`.
8. **Границы задачи.** Агент не меняет код вне описанного в файле задачи. Найденные
   попутно проблемы перечисляются в отчёте, а не исправляются.
9. **Отчёт.** По завершении: что изменено, результаты каждого пункта приёмки
   (с выводом команд при ошибках), цифры замера, пропущенные проверки и причины.

## Локальное окружение

Все данные для проверок лежат на машине разработчика вне репозитория. Агент
использует их напрямую и ничего в этих папках не меняет и не удаляет.

| Что | Путь |
| --- | --- |
| Коллекция ROM (No-Intro, `.zip`, 62 игры и оба BIOS) | `E:\Emulation\ROMS\Bit Corporation - Gamate\No-Intro` |
| BIOS UMC и BIT | там же: `[BIOS] Gamate (World).zip`, `[BIOS] Gamate (World) (Rev 1).zip` |
| MAME 0.289 | `C:\Source\gamate2gb\build\toolchains\mame\runtime\mame.exe` |
| Список ПО MAME | `C:\Source\gamate2gb\build\toolchains\mame\runtime\hash\gamate.xml` |
| RetroArch | `E:\Emulation\Emulators\RetroArch` |
| Zig 0.13.0 | `C:\Users\dspev\AppData\Local\Programs\Zig\0.13.0\zig.exe` (в `PATH`) |
| Android NDK r27d | `C:\Utilities\Toolchains\android-ndk-r27d` (в `PATH`) |
| Python 3.14 | `py` (в Git Bash `python` указывает на заглушку Microsoft Store) |

Ограничения:

- CMake и `gcc` не установлены; тесты собираются через `zig cc` (команды ниже).
- Pillow для Python не установлен; он нужен только `analysis/fortune-n-luck/replay.py`.
  При необходимости ставить его в виртуальное окружение внутри рабочего каталога
  задачи в `build/` и удалять вместе с ним.
- В `E:\Emulation\Emulators\RetroArch\cores` установлены рабочие ядра пользователя
  (`gam8_libretro.dll`, `gam82p_libretro.dll`). Их не заменять: для ручной проверки
  запускать RetroArch с `-L <путь к новой dll>` или через `tests/retroarch_smoke.py`.
- Скрипты, читающие ROM, запускать с `py -I`.

### Рабочий каталог задачи

Каждая задача работает в собственном каталоге `build/opt-<задача>/` (например,
`build/opt-T1/`) и удаляет его по завершении, в том числе при ошибке, после вывода
причины. В Git Bash:

```bash
export ZIG_GLOBAL_CACHE_DIR="$PWD/build/opt-T1/zig-cache"
W=build/opt-T1
mkdir -p "$W"
COLLECTION="E:/Emulation/ROMS/Bit Corporation - Gamate/No-Intro"
MAME="C:/Source/gamate2gb/build/toolchains/mame/runtime/mame.exe"
```

### Модульные тесты

```bash
zig cc -std=c11 -O2 -o "$W/gam8_devices.exe" tests/devices.c src/psg.c
zig cc -std=c11 -O2 -o "$W/gam8_presentation.exe" tests/presentation.c src/machine.c src/psg.c
"$W/gam8_devices.exe" && "$W/gam8_presentation.exe"
```

Если в задаче появляются новые исходные файлы, команды дополняются ими и
`CMakeLists.txt` обновляется так же.

### Проверка побитовой точности

1. До изменений подготовить коллекцию и эталонный фронтенд:
   ```bash
   py -I tests/prepare_collection.py "$COLLECTION" \
       "C:/Source/gamate2gb/build/toolchains/mame/runtime/hash/gamate.xml" "$W/ws"
   zig cc -std=c11 -O2 -o "$W/frontend-base.exe" \
       tests/frontend.c tests/traced_machine.c src/core.c src/psg.c
   ```
   `prepare_collection.py` распаковывает игры в `$W/ws/roms`, BIOS — в
   `$W/ws/system/gamate_bios_{umc,bit}.bin` и пишет `$W/ws/collection.json`.
2. После изменений собрать `frontend-new.exe` той же командой и сравнить:
   ```bash
   py -I tests/compare_builds.py "$W/ws" "$W/frontend-base.exe" "$W/frontend-new.exe"
   ```
   Скрипт создаётся в T0. Он запускает оба фронтенда для каждой игры и обеих ревизий BIOS
   с теми же аргументами и контрольными кадрами, что `tests/compare.py`
   (`frontend SYSTEM umc|bit ROM FRAMES OUTPUT TEST`, переменные `GAMATE_PSG` и
   `GAMATE_PCM`), и побайтно сравнивает кадры, PCM и трассу PSG.
3. Сравнение с MAME (`tests/run_comparison.py`) нужно только задачам, где это указано:
   ```bash
   py -I tests/run_comparison.py "$COLLECTION" "$MAME" "$W/frontend-new.exe" "$W/comparison.json"
   ```
   Отчёт сравнивается с отчётом, полученным тем же способом для `frontend-base.exe`.

## Карта кода

| Файл | Содержимое |
| --- | --- |
| `src/machine.h` | `cpu_t`, `psg_t`, `machine_t`, публичный API машины |
| `src/machine.c` | шина, картридж и защита, VRAM, `scanline`, `machine_cycle`, `machine_frame`, `machine_linked_frame`, CRC32 |
| `src/cpu_ops.inc` | сгенерированный покадровый автомат 6502 (`cpu_tick`) |
| `src/cpu_alu.inc` | сгенерированные операции АЛУ |
| `src/resample.inc` | ресемплер AY → 48 кГц (`filter_init`, `source_sample`, `output_sample`) |
| `src/psg.c` | AY-3-8910 (`psg_write`, `psg_tick`) |
| `src/core.c` | libretro API, палитры, ghosting, вывод кадра и звука |
| `src/state.inc` | сохранение и загрузка состояния |
| `src/netplay.inc` | сетевой кабель связи |
| `tests/devices.c` | тесты машины и устройств |
| `tests/presentation.c` | тесты вывода, палитр, ghosting, состояния |
| `tests/frontend.c` | минимальный фронтенд для сравнения с MAME и между сборками |
| `tests/prepare_collection.py`, `tests/compare.py`, `tests/reference.py`, `tests/run_comparison.py` | подготовка коллекции и сравнение с MAME |
| `analysis/fortune-n-luck/replay.py` | сценарий Fortune n Luck, в том числе связанный (`--link`) |
| `tests/traced_machine.c` | сборка машины с трассировкой тактов и записей PSG |
| `tools/generate_cpu.py` | генератор `cpu_ops.inc` и `cpu_alu.inc` из MAME |
