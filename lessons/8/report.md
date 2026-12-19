# Лабораторная 8. Компилятор, UB и инструменты проверки

## Стенд

- CPU: 11th Gen Intel(R) Core(TM) i9-11900KF @ 3.50GHz
- ОС: WSL2 Linux
- gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0, clang 21.1.8, valgrind 3.26.0
- Замеры времени: `taskset -c 2`
- Папки `1` … `8`: `src` (исходники), `out` (логи и ассемблер в `out/asm`), `docs` (график). Запуск всего: `run_all.sh` (`run_all.ps1` из Windows), бинарники собираются в `build/`.

---

## Часть 1. Флаги

`1/src/optbench.c`: `N = 1 000 000`, `add_arrays` с `noinline`, результат в `volatile`, 5 прогонов по 200 вызовов, медиана (она не зависит от одного выброса), `clock_gettime(CLOCK_MONOTONIC)`.

```bash
gcc -O0 optbench.c -o opt_O0      
gcc -O3 -march=native optbench.c -o opt_native
size -A opt_*
```

| Флаги | Время, нс/эл | min – max | `.text`, байт | Векторные инструкции |
| :--- | :---: | :---: | :---: | :--- |
| `-O0` | 1.438 | 1.395 – 1.486 | 940 | нет |
| `-O1` | 0.569 | 0.501 – 0.641 | 788 | нет |
| `-O2` | 0.604 | 0.588 – 0.754 | 852 | нет |
| `-O3` | 0.443 | 0.383 – 0.449 | 1112 | `xmm` (SSE) |
| `-O3 -march=native` | 0.432 | 0.394 – 0.441 | 1180 | `ymm` (AVX2) |

![Время по флагам](1/docs/opt-time.png)

Ассемблер (`1/out/asm/`):
- `-O0`: переменные и указатели в стеке, около 20 инструкций на элемент.
- `-O1`, `-O2`: цикл из 6 инструкций в регистрах, без векторов:
  ```
  mov  (%r8,%rax,4),%edx
  add  (%rsi,%rax,4),%edx
  mov  %edx,(%rdi,%rax,4)
  add  $0x1,%rax
  cmp  %rax,%rcx
  jne  1400
  ```
- `-O3`: проверка пересечения массивов, затем `movdqu`/`paddd`/`movups` по 4 числа и скалярный остаток.
- `-O3 -march=native`: `vpaddd` на `ymm`, по 8 чисел.

Выводы:
- Основной выигрыш даёт `-O1` (в 2.5 раза быстрее `-O0`). `-O1` и `-O2` различаются в пределах шума.
- `-O3` быстрее `-O2` примерно на 25–30% за счёт SSE. `-march=native` почти ничего не добавил (0.443 → 0.432).
- **Почему `-O3` может быть медленнее `-O2`:** больше код (у меня `.text` 852 → 1112 байт) и накладные расходы на проверки и остаток цикла на коротких массивах.
- **Почему `-O3 -march=native` может не запуститься на другой машине:** в нём инструкции AVX2, на процессоре без них будет `SIGILL`.

---

## Часть 2. Семь программ с UB

Исходники: `2/src/ub1…ub7.c`. Сборка `gcc`/`clang -std=c17 -Wall -g`, `-O0` и `-O2`. Лог: `2/out/log.txt`, ассемблер: `2/out/asm/`.

| # | Что делает | gcc -O0 | gcc -O2 | clang -O0 | clang -O2 |
| :-: | :--- | :---: | :---: | :---: | :---: |
| 1 | `x + 1 > x`, `INT_MAX` | 1 | 1 | 0 | 1 |
| 2 | `x << 8`, `-1` | -256 | -256 | -256 | -256 |
| 3 | `x << 64`, `1` | 0 | 0 | 1 | 140730049393400 |
| 4 | `*p`, потом `p == NULL`, `NULL` | segfault | segfault | segfault | segfault |
| 5 | `contains(100)`, `i <= 10` | 0 | 1 | 0 | 0 |
| 6 | `foo(&i, (short *)&i)` | 10 | 5 | 10 | 5 |
| 7 | чтение неинициализированной `x` | 1 | 2 | 1 | -1209530952 |

Что показал ассемблер:
- **1.** gcc свернул функцию в `mov $0x1,%eax; ret` уже на `-O0` (свёртка в константу до запуска). С `-fwrapv`: `cmp $0x7fffffff,%edi; setne %al`.
- **2.** `shl $0x8,%eax`: оптимизировать нечего, поэтому везде -256. В `-std=c++20` UBSan молчит (сдвиг определён), в `-std=c++17` ругается как в C.
- **3.** gcc: `xor %eax,%eax; ret` (константа 0). clang `-O2`: одно `ret`, возвращается мусор из регистра.
- **4.** gcc `-O2`: `mov (%rdi),%eax; ret`, проверка `p == NULL` удалена.
- **5.** gcc `-O2`: `mov $0x1,%eax; ret`, цикл и массив удалены.
- **6.** gcc `-O2`: `movl $0x5,(%rdi); mov %ax,(%rsi); mov $0x5,%eax`, ответ 5 подставлен как константа.
- **7.** gcc `-O2`: `mov $0x2,%eax; ret`, ветки нет.

UBSan (`gcc -O1/-O2 -g -fsanitize=undefined -fno-sanitize-recover=all`, `clang -O1`):

| # | gcc -O1 / -O2 | clang -O1 |
| :-: | :--- | :--- |
| 1 | молчит | `signed integer overflow: 2147483647 + 1` (строка 4) |
| 2 | `left shift of negative value -1` (строка 3) | то же |
| 3 | `shift exponent 64 is too large for 64-bit type` (строка 4) | то же |
| 4 | `load of null pointer of type 'int'` (строка 4) | то же |
| 5 | `index 10 out of bounds for type 'int [10]'` (строка 8) | то же |
| 6 | молчит | молчит |
| 7 | молчит | молчит |

Почему часть случаев не поймана: в случае 1 gcc сворачивает выражение в константу до вставки проверок санитайзера; у UBSan нет проверок на strict aliasing (6) и на неинициализированные значения (7).

---

## Часть 3. ASan

```bash
gcc -O1 -g -fno-omit-frame-pointer -fsanitize=address prog.c -o prog_asan     # heap.c на -O0
clang -O0 -g -fsanitize=address -fsanitize-address-use-after-return=always uar.c -o uar_asan
ASAN_OPTIONS=detect_stack_use_after_return=1 ./uar_asan
```

| # | Программа | Ошибка | Ключевые строки |
| :-: | :--- | :--- | :--- |
| 1 | `malloc(16)`, `p[24] = 1` | `heap-buffer-overflow` | `WRITE of size 1`, `located 8 bytes after 16-byte region`, `SUMMARY: ... heap.c:5 in main` |
| 2 | `local[argc + 100]` | `stack-buffer-overflow` | `READ of size 4`, `[48, 448) 'local' <== Memory access at offset 452 overflows this variable`, `stack.c:5` |
| 3 | `a[argc + 100]` | `global-buffer-overflow` | `READ of size 4`, `located 4 bytes after global variable 'a' ... of size 400`, `global.c:5` |
| 4 | `free(p); p[0]` | `heap-use-after-free` | `READ of size 4`, `located 0 bytes inside of 40-byte region`, `uaf.c:8` |
| 5 | адрес локальной после возврата | `stack-use-after-return` | `READ of size 4`, `located in stack of thread T0 at offset 32 in frame`, `uar.c:11:25` |

**Почему `-O1` прячет первый пример.** На `-O1` ASan молчит, код возврата 0. В ассемблере (`3/out/asm/heap_asan_O1_main.txt`) от `main` осталось `mov $0x0,%eax; ret`: `malloc`, запись и `free` удалены, потому что результат нигде не используется. Проверять ASan нечего.

---

## Часть 4. MSan, LSan, TSan

```bash
clang -O1 -g -fsanitize=memory uninit.c -o uninit_msan
gcc -O1 -g -fsanitize=address leak.c -o leak_asan
clang++ -O1 -g -fsanitize=thread -pthread race.cpp -o race_tsan
```

**MSan (`uninit.c`).** На `-O1` вывода нет, код возврата 1 (clang выбрал ветку и убрал проверку). На `-O0` (`4/out/msan_O0.txt`):
```
WARNING: MemorySanitizer: use-of-uninitialized-value
    #0 ... in main 4/src/uninit.c:4:9
SUMMARY: MemorySanitizer: use-of-uninitialized-value 4/src/uninit.c:4:9 in main
```

**ASan на `uninit.c`:** вывода нет, код 0.

**LSan (`leak.c`):**
```
ERROR: LeakSanitizer: detected memory leaks
Direct leak of 10 byte(s) in 1 object(s) allocated from:
    #1 ... in main 4/src/leak.c:4
SUMMARY: AddressSanitizer: 10 byte(s) leaked in 1 allocation(s).
```

**TSan (`race.cpp`):**
```
WARNING: ThreadSanitizer: data race
  Write of size 1 ... by thread T2:   race.cpp:16   (ready = true)
  Previous read of size 1 ... by thread T1:   race.cpp:10   (while (!ready))
  Location is global 'ready' of size 1
SUMMARY: ThreadSanitizer: data race 4/src/race.cpp:16:15
```
У g++ второе предупреждение про `data` (`race.cpp:11` и `:15`).

**MSan или TSan вместе с ASan:**
```
clang: error: invalid argument '-fsanitize=address' not allowed with '-fsanitize=memory'
clang: error: invalid argument '-fsanitize=address' not allowed with '-fsanitize=thread'
```

Ответы:
- **ASan не ловит неинициализированное чтение:** он отслеживает границы и освобождённую память, но не то, записано ли значение.
- **MSan сообщает:** `use-of-uninitialized-value`: в условие попало значение, которое не записывали.
- **LSan и `valgrind --leak-check=full`:** оба нашли те же 10 байт. LSan встроен в ASan и быстрее, Valgrind работает без пересборки и делит утечки на definitely/indirectly/possibly lost.
- **Гонка и `volatile`:** один поток пишет `ready`, другой читает его без синхронизации. `volatile` не делает доступ атомарным и не задаёт порядок между потоками.

---

## Часть 5. Valgrind

```bash
gcc -O0 -g heap.c -o heap          # так же leak.c, uninit.c, uaf.c
g++ -O1 -g -pthread race.cpp -o race
gcc -O1 -g stack.c -o stack        # так же global.c
valgrind --leak-check=full ./heap  # ./leak
valgrind ./uninit                  # ./stack ./global ./uaf
valgrind --tool=helgrind ./race
```

| Программа | Что показал Valgrind |
| :--- | :--- |
| `heap` | `Invalid write of size 1`, `Address ... is 8 bytes after a block of size 16 alloc'd` |
| `leak` | `10 bytes in 1 blocks are definitely lost` |
| `uninit` | `Conditional jump or move depends on uninitialised value(s)` |
| `race` (helgrind) | `Possible data race during write of size 1 ... data symbol "ready"`, всего 5 ошибок |
| `stack` | `Syscall param exit_group(status) contains uninitialised byte(s)` |
| `global` | 0 ошибок |
| `uaf` | `Invalid read of size 4`, `Address ... is 0 bytes inside a block of size 40 free'd` |

1. **Что поймал Valgrind, а ASan нет:** неинициализированное чтение. **ASan, а Valgrind нет:** выход за границы стековой и глобальной переменной.
2. **Почему Valgrind не видит стек и глобальные:** он знает только блоки из `malloc`. Границы локальных и глобальных объектов компилятор знает при сборке и расставляет вокруг них проверки (ASan), а в готовом бинарнике их нет.
3. **Valgrind на сборке с ASan** (`valgrind heap_asan_O0`):
   ```
   ASan runtime does not come first in initial library list; you should either link runtime to your application or manually preload it with LD_PRELOAD.
   HEAP SUMMARY: ... total heap usage: 0 allocs, 0 frees
   ERROR SUMMARY: 0 errors from 0 contexts
   ```
   ASan под Valgrind не запустился, ошибок не найдено.
4. **Библиотека с ошибкой** (`lib.c`: `fill` пишет `p[0..n]`, на элемент больше):

   | Вариант | Результат |
   | :--- | :--- |
   | `main` с ASan, библиотека без ASan | ошибки нет, `p[9] = 9`, код 0 |
   | `main` с ASan, библиотека с ASan | `heap-buffer-overflow`, `WRITE of size 4`, `0 bytes after 40-byte region`, `lib.c:3 in fill` |
   | обычная сборка под Valgrind | `Invalid write of size 4 at fill (lib.c:3)`, `0 bytes after a block of size 40 alloc'd` |

   ASan проверяет только код, собранный с ним. Valgrind проверяет готовый код целиком.

### Цена инструментов

`5/src/costbench.c`: сумма `10^7` элементов, 10 проходов (`10^8` сложений), `gcc -O1 -g`. Медиана из 5 внутренних прогонов; весь замер повторён 3 раза, в таблице медиана трёх.

| Запуск | Время, мс | Три значения, мс | Замедление |
| :--- | :---: | :--- | :---: |
| обычный | 37.0 | 44.5 / 37.0 / 36.8 | 1× |
| ASan | 68.1 | 81.0 / 68.1 / 67.0 | 1.8× |
| UBSan | 77.6 | 81.9 / 77.6 / 77.3 | 2.1× |
| Valgrind | 349.5 | 349.5 / 351.6 / 344.3 | 9.4× |

### Сравнение инструментов

| Ошибка | ASan | UBSan | MSan | Valgrind |
| :--- | :---: | :---: | :---: | :---: |
| переполнение кучи | да | нет | нет | да |
| выход за границы на стеке | да | нет | нет | нет |
| выход за границы глобального | да | нет | нет | нет |
| use-after-free | да | нет | нет | да |
| use-after-return | да (clang) | нет | нет | нет |
| утечка | да (LSan) | нет | нет | да |
| неинициализированное чтение | нет | нет | да (`-O0`) | да |
| переполнение, сдвиг, NULL, индекс | нет | да (кроме свёрнутого в gcc случая 1) | нет | нет |
| гонка данных | нет | нет | нет | Helgrind |

---

## Часть 6. Алиасинг и `restrict`

```bash
gcc -O2 alias.c -o alias
gcc -O2 -fno-strict-aliasing alias.c -o alias_no_sa
gcc -O2 -fopt-info-vec-all alias.c -c
```

`x[i] = y[i] + z[i]`, `int`, `N = 1024`. Результат везде `a[N-1] = 3069`, `-fno-strict-aliasing` ничего не изменил.

| Сборка | Ассемблер (`6/out/asm/`) |
| :--- | :--- |
| `-O2`, без `restrict` | скалярный цикл; `-fopt-info-vec-all`: `couldn't vectorize loop` |
| `-O2`, с `restrict` | векторный цикл `movdqu`/`paddd`/`movups` по 4 элемента и скалярный остаток |
| `-O3`, без `restrict` | `loop versioned for vectorization because of possible aliasing` (версии цикла и проверка пересечения) |
| `-O3`, с `restrict` | только векторный цикл и остаток, без проверки |

Компилятор боится, что `x` пересекается с `y` или `z`: запись в `x[i]` могла бы изменить данные, которые читаются позже. `restrict` обещает, что пересечения нет, и проверка не нужна.

Пересекающиеся буферы (`overlap.c`): `scale(dst, src, n)`: `dst[i] = src[i] * 2`, вызов `scale(a + 1, a, 15)`, массив из 16 единиц.

| Сборка | Без `restrict` | С `restrict` |
| :--- | :--- | :--- |
| gcc `-O0` | `1 2 4 8 16 ... 32768` | `1 2 4 8 16 ... 32768` |
| gcc `-O2` | `1 2 4 8 16 ... 32768` | `1 2 2 2 2 4 2 2 2 4 2 2 2 4 8 16` |
| gcc `-O3` | `1 2 4 8 16 ... 32768` | `1 2 2 2 2 2 2 2 2 2 2 2 2 4 2 2` |
| clang `-O0`, `-O2`, `-O3` | `1 2 4 8 16 ... 32768` | `1 2 4 8 16 ... 32768` |

У clang результат с `restrict` не изменился: он не воспользовался обещанием в этой функции. Результат с `restrict` не «правильный», а следствие UB.

---

## Часть 7. Контракты

### 1. `[[assume(x >= 0)]]` (`g++ -std=c++23 -O2`)

```
half_plain:  mov %edi,%eax; shr $0x1f,%eax; add %edi,%eax; sar $1,%eax; ret
half:        mov %edi,%eax; sar $1,%eax; ret
```

| | `half_plain(-1)` | `half(-1)` |
| :--- | :---: | :---: |
| `-O2` | 0 | -1 |
| `-O0` | 0 | 0 |

- Пообещали: `x >= 0`. Ложное обещание это UB, компилятор строит код в расчёте на него.
- От `assert` отличается тем, что ничего не проверяет и работает на оптимизацию.

### 2. `__builtin_assume_aligned(p, 32)`

Вызов `store16(buf + 1, 2.0f)`, адрес кратен только 4.

| Сборка | Результат |
| :--- | :--- |
| gcc `-O2`, `-O3 -march=native` | `sum16(buf) = 16.0`, затем segfault; в ассемблере `movaps %xmm0,(%rdi)` |
| gcc `-fsanitize=alignment` / `undefined`, `-O2` | без сообщений, `sum16(buf + 1) = 32.0` |
| clang `-fsanitize=alignment`, `-O2` | `assumption of 32 byte alignment for pointer of type 'float *' failed`, `address is 4 aligned, misalignment offset is 4 bytes` (`aligned.c:13:41`), затем SEGV |

- Пообещали: адрес кратен 32. Ложное обещание дало `movaps` по невыровненному адресу, то есть падение.
- От `assert` отличается тем, что ничего не проверяет.

### 3. `__builtin_unreachable()` в `default` (`gcc -O2`)

```
code_checked:  lea 0x5(%rdi,%rdi,4),%eax; mov $0xffffffff,%edx; add %eax,%eax
               cmp $0x4,%edi; cmovae %edx,%eax; ret
code_unreach:  lea 0x5(%rdi,%rdi,4),%eax; add %eax,%eax; ret
```

```
code_checked(7) = -1
code_unreach(7) = 80
```

- Пообещали: `x` всегда из `{0, 1, 2, 3}`. Удалены `cmp $4` и `cmovae`, то есть ветка `default`.
- От `assert` отличается тем, что значение вне `case` не проверяется, а просто считается невозможным.

---

## Часть 8. Inline asm

### 1. Сложение

`addq %2, %0` с ограничениями `"=r"(r) : "0"(a), "r"(b) : "cc"` (на x86 `add` двухоперандная). На `-O0` и `-O2` пары `(2,3)`, `(-5,3)`, `(-7,-8)`, `(10^12,1)`, `(0,-1)` дали `5, -2, -15, 1000000000001, -1`, как у обычного `a + b`.

### 2–3. rdtsc (`tsc.c`, 3 запуска)

| Что | Результат |
| :--- | :--- |
| частота по моему `rdtsc` | 3.504 ГГц |
| частота по `__rdtsc()` | 3.504 ГГц |
| цена замера | `rdtsc` 16–18 тиков, `lfence`+`rdtsc` 30–34, `rdtscp` 24 |
| пустой цикл | 0.368–0.393 тика TSC на итерацию, 0.105–0.112 нс |
| цикл с зависимыми загрузками | 4.59–4.96 тика TSC на итерацию, 1.31–1.42 нс |

- TSC считает с постоянной частотой (3.504 ГГц), а ядро под нагрузкой работает быстрее (в лабе 7 было около 4.7 ГГц), поэтому это не такты ядра.
- Без `lfence`/`rdtscp` `rdtsc` может выполниться раньше или позже окружающих инструкций.

### 4. `volatile` и `"memory"`

Два `rdtsc` подряд (`rdtsc() - rdtsc()`), `-O2`:

| | gcc 15 | clang 21 |
| :--- | :--- | :--- |
| с `volatile` | два `rdtsc` | два `rdtsc` |
| без `volatile` | два `rdtsc` | `xorl %eax,%eax; ret`, оба `rdtsc` пропали |

Без `volatile` результат asm для компилятора зависит только от входов, поэтому одинаковые вызовы можно слить, а неиспользуемый удалить. gcc этого не сделал, но стандарт разрешает.

`"memory"` (`clobber.c`): asm пишет 42 в `x` через указатель, функция возвращает `x`.

| | без `"memory"` | с `"memory"` |
| :--- | :---: | :---: |
| gcc `-O0` | 42 | 42 |
| gcc `-O2` | 1 | 42 |
| clang `-O0`, `-O2` | 42 | 42 |

`"memory"` запрещает компилятору держать значения из памяти в регистрах через asm, переставлять обращения к памяти через него и удалять записи перед ним. Это барьер для компилятора, не для процессора.

### 5. asm, `a + b`, интринсик (`add_compare.c`)

Результат одинаковый: `5 5 5 | 7 7 | -4 -4 -4`.

| Ситуация | Обычный `a + b` | asm | Интринсик `_addcarry_u64` |
| :--- | :--- | :--- | :--- |
| `2 + 3` | `mov $5,%eax; ret` | `mov $3,%edx; mov $2,%eax; addq %rdx,%rax` | свёрнуто в 5 |
| `x + 0` | `mov %rdi,%rax; ret` | `xor %edx,%edx; addq %rdx,%rax` | |
| сумма по массиву | обычный цикл | то же, по одному сложению | |

Обычный код компилятор может свернуть, переставить и векторизовать; asm для него чёрный ящик, и он ничего из этого не делает.
