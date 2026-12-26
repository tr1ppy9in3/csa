# Задание 19. SGEMM

C, OpenMP, интринсики AVX-512 и AVX2. Платформа: Linux/WSL x86-64.

Зависимости: `gcc` с OpenMP, `lscpu`, Python 3 (тесты и генерация данных), `python3-matplotlib` (графики).

## Стенд и окружение

Замеры в `docs/` сняты на машине (полный вывод в `out/system.txt`, краткая сводка в `docs/system_summary.txt`):

- CPU: 11th Gen Intel Core i9-11900KF @ 3.50GHz (Rocket Lake, x86-64), 8 физических ядер / 16 логических потоков (`Thread(s) per core: 2`).
- Кэши: L1d 48 КиБ/ядро (384 КиБ суммарно), L2 512 КиБ/ядро (4 МиБ), L3 16 МиБ.
- Память: RAM 15 GiB (выделено WSL2), Swap 4.0 GiB.
- ОС и тулчейн: Linux `6.18.58.1-microsoft-standard-WSL2`, GCC `15.2.0` (`-O3 -march=native -fopenmp -Wall -Wextra`), Python `3.14.4`, Matplotlib `3.10.7+dfsg1`.
- Привязка в бенчмарках: `OMP_PROC_BIND=close`, `OMP_PLACES=cores` (для `p ≤ 8`) и `OMP_PLACES=threads` (для `p = 16`).
- Входы генератора для бенчмарков: `seed_a=1`, `seed_b=2`.

Ускорителей нет. В WSL2 гипервизор ограничивает контроль физического размещения потоков и частоты CPU, поэтому на коротких прогонах и при высокой нагрузке возможен шум.

## Команды

```bash
./scripts/build.sh                  # собрать sgemm, check, bw, peak (run.sh сам пересобирает устаревший out/sgemm)
./run.sh N A.bin B.bin C.bin        # посчитать C = A * B
./scripts/test.sh                   # быстрая проверка корректности и контракта
./scripts/test.sh --full            # расширенные проверки размеров и перестановок
./scripts/test.sh --sanitize        # прогон с ASan/UBSan
./scripts/experiments.sh            # эксперименты по расписанию, блокировке, малым N, векторизации и perf stat
./scripts/bench.sh                  # полный прогон проверок, замеров и графиков
python3 scripts/plot.py             # перестроить графики по сохранённым docs/result_*.txt
```

Пример генерации входов и проверки результата:

```bash
./scripts/build.sh
out/check gen 257 rand /tmp/A.bin 1
out/check gen 257 rand /tmp/B.bin 2
./run.sh 257 /tmp/A.bin /tmp/B.bin /tmp/C.bin
out/check cmp 257 /tmp/A.bin /tmp/B.bin /tmp/C.bin
```

## Контракт и структура

Формат файлов: плотные квадратные матрицы `N × N`, row-major, `float32` little-endian, ровно `4N²` байт. Коды возврата: `0` — ок; `1` — несовпадение результата (`out/check cmp`); `2` — ошибка аргументов, данных, ввода-вывода или недоступной ISA (при явном запросе).

| Путь | Что там |
| :-- | :-- |
| `run.sh` | обёртка запуска по контракту |
| `scripts/` | сборка, тесты, эксперименты, бенчмарки, графики |
| `src/` | `sgemm.c`, эталон `check.c`, замер памяти `bw.c`, замер пика `peak.c` |
| `docs/` | результаты замеров (`result_*.txt`), экспериментов (`exp_*.txt`), сводка стенда и графики |
| `out/` | бинарники и `system.txt` (в git не попадает) |
| `REPORT.md` | отчёт по реализации и результатам |

Переменные окружения:

- `OMP_NUM_THREADS` — число потоков (по умолчанию по числу физических ядер).
- `SGEMM_MODE=ijk|ikj|opt` — алгоритм (по умолчанию `opt`).
- `SGEMM_ISA=avx512|avx2|generic` — принудительный выбор микроядра (по умолчанию автовыбор: AVX-512, иначе AVX2+FMA, иначе `generic`).
- `SGEMM_LIST_ISA=1` — список поддерживаемых микроядер.
- `SGEMM_WARMUP`, `SGEMM_REPS` — число прогревочных и измеряемых повторов.

Собирается с `-march=native`, так что бинарник нужно компилировать на той же машине, где он запускается. `scripts/build.sh` пересобирает только устаревшие цели (смотрит на исходники, заголовки, флаги и сам скрипт).
