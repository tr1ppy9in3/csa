tr1pp@serpentine-pc:/mnt/d/Sync/Study/M1.1/УВК/6/6.B$ llvm-mca -mcpu=skylake -iterations=100 < src/loop.s
warning: found a return instruction in the input assembly sequence.
note: program counter updates are ignored.

[0] Code Region - sum_k8

Iterations:        100
Instructions:      2800
Total Cycles:      713
Total uOps:        3800

Dispatch Width:    6
uOps Per Cycle:    5.33
IPC:               3.93
Block RThroughput: 6.3


Instruction Info:
[1]: #uOps
[2]: Latency
[3]: RThroughput
[4]: MayLoad
[5]: MayStore
[6]: HasSideEffects (U)

[1]    [2]    [3]    [4]    [5]    [6]    Instructions:
 1      1     0.25                        cmpq  $7, %rsi
 1      1     0.50                        jbe   .L32
 1      1     0.50                        leaq  -8(%rsi), %rcx
 1      0     0.17                        vxorps        %xmm7, %xmm7, %xmm7
 1      1     0.25                        movq  %rdi, %rax
 1      1     0.33                        vmovaps       %xmm7, %xmm3
 1      1     0.33                        vmovaps       %xmm7, %xmm6
 1      1     0.33                        vmovaps       %xmm7, %xmm1
 1      1     0.25                        movq  %rcx, %rdx
 1      1     0.33                        vmovaps       %xmm7, %xmm5
 1      1     0.50                        shrq  $3, %rdx
 1      1     0.33                        vmovaps       %xmm7, %xmm2
 1      1     0.33                        vmovaps       %xmm7, %xmm4
 1      1     0.50                        shlq  $5, %rdx
 1      1     0.33                        vmovaps       %xmm7, %xmm0
 1      1     0.50                        leaq  32(%rdi,%rdx), %rdx
 2      9     0.50    *                   vaddss        (%rax), %xmm0, %xmm0
 2      9     0.50    *                   vaddss        4(%rax), %xmm4, %xmm4
 1      1     0.25                        addq  $32, %rax
 2      9     0.50    *                   vaddss        -24(%rax), %xmm2, %xmm2
 2      9     0.50    *                   vaddss        -20(%rax), %xmm5, %xmm5
 2      9     0.50    *                   vaddss        -16(%rax), %xmm1, %xmm1
 2      9     0.50    *                   vaddss        -12(%rax), %xmm6, %xmm6
 2      9     0.50    *                   vaddss        -8(%rax), %xmm3, %xmm3
 2      9     0.50    *                   vaddss        -4(%rax), %xmm7, %xmm7
 1      1     0.25                        cmpq  %rax, %rdx
 1      1     0.50                        jne   .L29
 3      7     1.00                  U     retq


Resources:
[0]   - SKLDivider
[1]   - SKLFPDivider
[2]   - SKLPort0
[3]   - SKLPort1
[4]   - SKLPort2
[5]   - SKLPort3
[6]   - SKLPort4
[7]   - SKLPort5
[8]   - SKLPort6
[9]   - SKLPort7


Resource pressure per iteration:
[0]    [1]    [2]    [3]    [4]    [5]    [6]    [7]    [8]    [9]
 -      -     7.00   7.01   4.50   4.50    -     6.99   7.00    -

Resource pressure by instruction:
[0]    [1]    [2]    [3]    [4]    [5]    [6]    [7]    [8]    [9]    Instructions:
 -      -      -      -      -      -      -     0.01   0.99    -     cmpq      $7, %rsi
 -      -     0.98    -      -      -      -      -     0.02    -     jbe       .L32
 -      -      -      -      -      -      -     1.00    -      -     leaq      -8(%rsi), %rcx
 -      -      -      -      -      -      -      -      -      -     vxorps    %xmm7, %xmm7, %xmm7
 -      -      -     0.02    -      -      -     0.98    -      -     movq      %rdi, %rax
 -      -     0.02    -      -      -      -     0.98    -      -     vmovaps   %xmm7, %xmm3
 -      -      -     0.98    -      -      -     0.02    -      -     vmovaps   %xmm7, %xmm6
 -      -     0.98   0.02    -      -      -      -      -      -     vmovaps   %xmm7, %xmm1
 -      -     0.02    -      -      -      -      -     0.98    -     movq      %rcx, %rdx
 -      -      -      -      -      -      -     1.00    -      -     vmovaps   %xmm7, %xmm5
 -      -     0.01    -      -      -      -      -     0.99    -     shrq      $3, %rdx
 -      -      -     1.00    -      -      -      -      -      -     vmovaps   %xmm7, %xmm2
 -      -     0.99    -      -      -      -     0.01    -      -     vmovaps   %xmm7, %xmm4
 -      -     0.98    -      -      -      -      -     0.02    -     shlq      $5, %rdx
 -      -      -     0.01    -      -      -     0.99    -      -     vmovaps   %xmm7, %xmm0
 -      -      -      -      -      -      -     1.00    -      -     leaq      32(%rdi,%rdx), %rdx
 -      -     0.01   0.99   0.50   0.50    -      -      -      -     vaddss    (%rax), %xmm0, %xmm0
 -      -     0.01   0.99   0.50   0.50    -      -      -      -     vaddss    4(%rax), %xmm4, %xmm4
 -      -      -      -      -      -      -      -     1.00    -     addq      $32, %rax
 -      -     0.99   0.01   0.50   0.50    -      -      -      -     vaddss    -24(%rax), %xmm2, %xmm2
 -      -     0.01   0.99   0.50   0.50    -      -      -      -     vaddss    -20(%rax), %xmm5, %xmm5
 -      -     0.99   0.01   0.50   0.50    -      -      -      -     vaddss    -16(%rax), %xmm1, %xmm1
 -      -     0.01   0.99   0.50   0.50    -      -      -      -     vaddss    -12(%rax), %xmm6, %xmm6
 -      -     0.99   0.01   0.50   0.50    -      -      -      -     vaddss    -8(%rax), %xmm3, %xmm3
 -      -     0.01   0.99   0.50   0.50    -      -      -      -     vaddss    -4(%rax), %xmm7, %xmm7
 -      -      -      -      -      -      -      -     1.00    -     cmpq      %rax, %rdx
 -      -      -      -      -      -      -      -     1.00    -     jne       .L29
 -      -      -      -     0.50   0.50    -     1.00   1.00    -     retq
