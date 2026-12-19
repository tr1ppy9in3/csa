### taskset -c 2 perf stat -r 5 -e task-clock,cycles,instructions,branches,branch-misses,cache-references,cache-misses,page-faults ./heat --n 2048 --steps 200

```
Performance counter stats for './heat --n 2048 --steps 200' (5 runs):

         33980.53 msec task-clock                                                              ( +-  2.91% )
     163211306781      cycles                                                                  ( +-  2.71% )
      46327217651      instructions                                                            ( +-  0.00% )
       6178093953      branches                                                                ( +-  0.01% )
       1356739553      branch-misses                                                           ( +-  0.01% )
       8411207461      cache-references                                                        ( +-  0.83% )
       3691855845      cache-misses                                                            ( +-  2.41% )
            12359      page-faults                                                             ( +-  0.00% )

     33.989833328 +- 0.989976151 seconds time elapsed  ( +-  2.91% )
```

### taskset -c 2 perf record -e cpu-clock -o /tmp/perf.data ./heat --n 2048 --steps 200 > /dev/null

```
perf report -i /tmp/perf.data --stdio --no-children | head -n 30
perf annotate -i /tmp/perf.data --stdio step | head -n 65
WARNING: Kernel address maps (/proc/{kallsyms,modules}) are restricted,
check /proc/sys/kernel/kptr_restrict and /proc/sys/kernel/perf_event_paranoid.

Samples in kernel functions may not be resolved if a suitable vmlinux
file is not found in the buildid cache or in the vmlinux path.

Samples in kernel modules won't be resolved at all.

If some relocation was applied (e.g. kexec) symbols may be misresolved
even with a suitable vmlinux or kallsyms file.

Couldn't record kernel reference relocation symbol
Symbol resolution may be skewed if relocation was used (e.g. kexec).
Check /proc/kallsyms permission or run as root.
[ perf record: Woken up 23 times to write data ]
Failed to open /proc/schedstat
[ perf record: Captured and wrote 5.583 MB /tmp/perf.data (146298 samples) ]
Warning:
Kernel address maps (/proc/{kallsyms,modules}) were restricted.

Check /proc/sys/kernel/kptr_restrict before running 'perf record'.

As no suitable kallsyms nor vmlinux was found, kernel samples
can't be resolved.

Samples in kernel modules can't be resolved as well.

# To display the perf.data header info, please use --header/--header-only options.
#
#
# Total Lost Samples: 0
#
# Samples: 146K of event 'cpu-clock'
# Event count (approx.): 36574500000
#
# Overhead  Command  Shared Object     Symbol
# ........  .......  ................  ......................
#
    96.25%  heat     heat              [.] step
     1.70%  heat     heat              [.] temperature_hist
     0.86%  heat     libc.so.6         [.] 0x00000000001a7d09
     0.54%  heat     heat              [.] total_heat
     0.53%  heat     heat              [.] max_temp
     0.02%  heat     libc.so.6         [.] 0x00000000001a7d0b
     0.02%  heat     heat              [.] main
     0.02%  heat     [unknown]         [k] 0xffffffff87250f2b
     0.01%  heat     [unknown]         [k] 0xffffffff86294673
     0.01%  heat     [unknown]         [k] 0xffffffff87250733
     0.00%  heat     [unknown]         [k] 0xffffffff863161a2
     0.00%  heat     [unknown]         [k] 0xffffffff865c4102
     0.00%  heat     libc.so.6         [.] 0x00000000001a79c0
     0.00%  heat     libc.so.6         [.] 0x00000000001a7cf4
     0.00%  heat     [unknown]         [k] 0xffffffff862c5d09
     0.00%  heat     [unknown]         [k] 0xffffffff86632274
     0.00%  heat     [unknown]         [k] 0xffffffff872381db
     0.00%  heat     [unknown]         [k] 0xffffffff8658b3e7
     0.00%  heat     heat              [.] memcpy@plt
 Percent |      Source code & Disassembly of heat for cpu-clock (140817 samples, percent: local period)
-------------------------------------------------------------------------------------------------------
         :
         :
         :
         : 3    Disassembly of section .text:
         :
         : 5    0000000000001920 <step>:
         : 6    }
         :
         : 8    /* Не встраиваем: иначе perf покажет все время в main. */
         : 9    __attribute__((noinline))
         : 10   static void step(const float *cur, float *next, const int *metal, int n) {
         : 11   for (int j = 1; j < n - 1; j++) {
    0.00 :   1920:   lea    -0x1(%rcx),%r10d
    0.00 :   1924:   cmp    $0x1,%r10d
    0.00 :   1928:   jle    1a7d <step+0x15d>
         : 15   for (int i = 1; i < n - 1; i++) {
         : 16   size_t k = (size_t)i * (size_t)n + (size_t)j;
    0.00 :   192e:   movslq %ecx,%r8
    0.00 :   1931:   mov    %rdi,%rax
    0.00 :   1934:   movss  0x6d0(%rip),%xmm4        # 200c <_IO_stdin_used+0xc>
         : 20   static void step(const float *cur, float *next, const int *metal, int n) {
    0.00 :   193c:   push   %r13
    0.00 :   193e:   lea    0x0(,%r8,4),%rdi
         :
         : 24   float am = metal[k] ? ALPHA_METAL : ALPHA_POLYMER;
    0.00 :   1946:   movss  0x6b6(%rip),%xmm3        # 2004 <_IO_stdin_used+0x4>
         : 26   static void step(const float *cur, float *next, const int *metal, int n) {
    0.00 :   194e:   push   %r12
    0.00 :   1950:   mov    %r10d,%r13d
    0.00 :   1953:   mov    %rdi,%r9
    0.00 :   1956:   push   %rbp
    0.00 :   1957:   lea    0x4(%rdx,%rdi,1),%r12
    0.00 :   195c:   lea    0x4(%rax,%rdi,1),%rbp
         : 33   float am = metal[k] ? ALPHA_METAL : ALPHA_POLYMER;
    0.00 :   1961:   movss  0x69f(%rip),%xmm5        # 2008 <_IO_stdin_used+0x8>
         : 35   static void step(const float *cur, float *next, const int *metal, int n) {
    0.00 :   1969:   push   %rbx
    0.00 :   196a:   neg    %r9
    0.00 :   196d:   lea    0x4(%rsi,%rdi,1),%rbx
         : 39   size_t k = (size_t)i * (size_t)n + (size_t)j;
    0.00 :   1972:   mov    $0x1,%r11d
    0.00 :   1978:   nopl   0x0(%rax,%rax,1)
    0.00 :   1980:   mov    %rbx,%rsi
    0.00 :   1983:   mov    %rbp,%rdx
    0.00 :   1986:   mov    %r12,%rax
         : 45   for (int i = 1; i < n - 1; i++) {
    0.00 :   1989:   mov    $0x1,%ecx
    0.00 :   198e:   xchg   %ax,%ax
         : 48   float am = metal[k] ? ALPHA_METAL : ALPHA_POLYMER;
    0.30 :   1990:   movaps %xmm3,%xmm8
    0.04 :   1994:   cmpl   $0x0,(%rax)
    0.27 :   1997:   je     199d <step+0x7d>
    0.17 :   1999:   movaps %xmm5,%xmm8
         : 53   float an = metal[k - 1] ? ALPHA_METAL : ALPHA_POLYMER;
    0.20 :   199d:   movaps %xmm3,%xmm9
    0.04 :   19a1:   cmpl   $0x0,-0x4(%rax)
    1.05 :   19a5:   je     19ab <step+0x8b>
    0.20 :   19a7:   movaps %xmm5,%xmm9
         : 58   float as = metal[k + 1] ? ALPHA_METAL : ALPHA_POLYMER;
    0.30 :   19ab:   movaps %xmm3,%xmm7
    0.09 :   19ae:   cmpl   $0x0,0x4(%rax)
    1.12 :   19b2:   je     19b7 <step+0x97>
    0.51 :   19b4:   movaps %xmm5,%xmm7
```

### python3 bench_10.py ./heat --n 2048 --steps 200 | tee build/baseline_10runs.txt
