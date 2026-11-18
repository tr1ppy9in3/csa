"mul_ijk":
        mov     r9d, DWORD PTR "n"[rip]
        test    r9d, r9d
        jle     .L24
        push    rbp
        mov     eax, r9d
        mov     r10d, r9d
        mov     r8d, OFFSET FLAT:"c"
        shr     r10d, 2
        mov     esi, OFFSET FLAT:"a"
        mov     r11d, r10d
        sal     r10d, 2
        mov     rbp, rsp
        push    r15
        sal     r11, 5
        push    r14
        push    r13
        lea     r13d, [r9-1]
        push    r12
        push    rbx
        lea     rbx, [rax+rax*2]
        mov     rdi, rbx
        sal     rbx, 8
        sal     rdi, 11
        lea     r12, "a"[rdi]
.L3:
        cmp     r13d, 2
        jbe     .L13
.L11:
        lea     r15, [r11+r8]
        lea     rcx, "b"[rdi]
        mov     r14, r8
.L5:
        mov     rax, rcx
        mov     rdx, rsi
        vxorpd  xmm0, xmm0, xmm0
        sub     rax, rdi
.L4:
        vbroadcastsd    ymm1, QWORD PTR [rdx]
        add     rax, 6144
        add     rdx, 8
        vfmadd231pd     ymm0, ymm1, YMMWORD PTR [rax-6144]
        cmp     rax, rcx
        jne     .L4
        vmovapd YMMWORD PTR [r14], ymm0
        add     r14, 32
        lea     rcx, [rax+32]
        cmp     r14, r15
        jne     .L5
        cmp     r10d, r9d
        je      .L6
        mov     r14d, r10d
.L12:
        lea     rax, [r14+rbx]
        mov     r15, rsi
        lea     rcx, "b"[0+rax*8]
        sub     r15, OFFSET FLAT:"a"
.L8:
        lea     rax, "b"[0+r14*8]
        mov     rdx, rsi
        vxorpd  xmm0, xmm0, xmm0
.L7:
        vmovsd  xmm2, QWORD PTR [rax]
        add     rax, 6144
        add     rdx, 8
        vfmadd231sd     xmm0, xmm2, QWORD PTR [rdx-8]
        cmp     rax, rcx
        jne     .L7
        vmovsd  QWORD PTR "c"[r15+r14*8], xmm0
        inc     r14
        lea     rcx, [rax+8]
        cmp     r9d, r14d
        jg      .L8
        add     rsi, 6144
        add     r8, 6144
        cmp     rsi, r12
        jne     .L3
        vzeroupper
        pop     rbx
        pop     r12
        pop     r13
        pop     r14
        pop     r15
        pop     rbp
        ret
.L6:
        add     rsi, 6144
        add     r8, 6144
        cmp     rsi, r12
        jne     .L11
        vzeroupper
        pop     rbx
        pop     r12
        pop     r13
        pop     r14
        pop     r15
        pop     rbp
        ret
.L13:
        xor     r14d, r14d
        jmp     .L12
.L24:
        ret
"mul_ikj":
        push    rbp
        mov     rbp, rsp
        push    r15
        push    r14
        push    r13
        push    r12
        push    rbx
        and     rsp, -32
        mov     r15d, DWORD PTR "n"[rip]
        test    r15d, r15d
        jle     .L62
        lea     edx, [r15-3]
        mov     ebx, r15d
        mov     QWORD PTR [rsp-16], 0
        lea     eax, [r15-1]
        shr     edx
        and     ebx, 3
        mov     DWORD PTR [rsp-28], 0
        mov     r13d, r15d
        inc     edx
        mov     DWORD PTR [rsp-8], ebx
        xor     r8d, r8d
        shr     r13d, 2
        lea     rsi, [rdx+rdx]
        mov     DWORD PTR [rsp-4], eax
        mov     eax, OFFSET FLAT:"c"
        mov     QWORD PTR [rsp-24], rsi
        mov     esi, r15d
        and     esi, -4
.L30:
        xor     ecx, ecx
        cmp     r15d, 2
        jle     .L46
        mov     r9d, DWORD PTR [rsp-28]
        mov     DWORD PTR [rsp-32], r13d
        mov     ecx, r13d
        mov     edx, OFFSET FLAT:"b"
        xor     ebx, ebx
        xor     edi, edi
        sal     rcx, 5
        lea     r14, [r9+r9*2]
        sal     r14, 8
.L33:
        vmovsd  xmm6, QWORD PTR "a"[r8+rdi*8]
        vmovsd  xmm5, QWORD PTR "a"[r8+8+rdi*8]
        mov     r11d, edi
        cmp     DWORD PTR [rsp-4], 2
        vbroadcastsd    ymm3, xmm6
        vbroadcastsd    ymm4, xmm5
        je      .L48
        vmovapd ymm2, ymm3
        lea     r10, [rdx+6144]
        vmovapd ymm1, ymm4
        xor     r9d, r9d
.L43:
        vmovapd ymm0, YMMWORD PTR [rdx+r9]
        vfmadd213pd     ymm0, ymm2, YMMWORD PTR [rax+r9]
        vmovapd YMMWORD PTR [rax+r9], ymm0
        vfmadd231pd     ymm0, ymm1, YMMWORD PTR [r10+r9]
        vmovapd YMMWORD PTR [rax+r9], ymm0
        add     r9, 32
        cmp     rcx, r9
        jne     .L43
        mov     r9d, esi
        cmp     r15d, esi
        je      .L31
        mov     r12d, DWORD PTR [rsp-8]
        mov     r10d, esi
        mov     r13d, r12d
        cmp     r12d, 1
        je      .L32
.L42:
        mov     r12, QWORD PTR [rsp-16]
        add     r12, r9
        add     r9, rbx
        vmovapd xmm7, XMMWORD PTR "c"[0+r12*8]
        vfmadd132pd     xmm3, xmm7, XMMWORD PTR "b"[0+r9*8]
        vmovapd XMMWORD PTR "c"[0+r12*8], xmm3
        vfmadd132pd     xmm4, xmm3, XMMWORD PTR "b"[6144+r9*8]
        mov     r9d, r13d
        and     r9d, -2
        and     r13d, 1
        vmovapd XMMWORD PTR "c"[0+r12*8], xmm4
        je      .L31
        add     r10d, r9d
.L32:
        movsxd  r10, r10d
        mov     r12d, edi
        lea     r9d, [r11+1]
        lea     r13, [r14+r10]
        lea     r12, [r12+r12*2]
        vmovsd  xmm7, QWORD PTR "c"[0+r13*8]
        sal     r12, 8
        lea     r9, [r9+r9*2]
        add     r12, r10
        sal     r9, 8
        vfmadd132sd     xmm6, xmm7, QWORD PTR "b"[0+r12*8]
        add     r9, r10
        vfmadd132sd     xmm5, xmm6, QWORD PTR "b"[0+r9*8]
        vmovsd  QWORD PTR "c"[0+r13*8], xmm5
.L31:
        add     rdi, 2
        add     rbx, 1536
        add     rdx, 12288
        cmp     rdi, QWORD PTR [rsp-24]
        jne     .L33
        mov     r13d, DWORD PTR [rsp-32]
        lea     ecx, [r11+2]
.L46:
        mov     r9d, DWORD PTR [rsp-28]
        mov     rbx, QWORD PTR [rsp-16]
        lea     r10, [rcx+rcx*2]
        mov     edi, r13d
        sal     r10, 8
        sal     rdi, 5
        lea     r9, [r9+r9*2]
        lea     r14, [0+rbx*8]
        sal     r9, 8
        lea     rdx, "c"[r14]
        mov     QWORD PTR [rsp-40], r9
.L41:
        cmp     DWORD PTR [rsp-4], 2
        vmovsd  xmm2, QWORD PTR "a"[r14+rcx*8]
        mov     DWORD PTR [rsp-32], ecx
        jbe     .L47
        mov     r9d, esi
.L38:
        lea     rbx, "b"[0+r10*8]
        vbroadcastsd    ymm1, xmm2
        xor     r11d, r11d
.L35:
        vmovapd ymm0, YMMWORD PTR [rbx+r11]
        vfmadd213pd     ymm0, ymm1, YMMWORD PTR [rdx+r11]
        vmovapd YMMWORD PTR [rdx+r11], ymm0
        add     r11, 32
        cmp     r11, rdi
        jne     .L35
        cmp     esi, r15d
        je      .L36
        mov     r11d, esi
.L34:
        mov     ebx, r15d
        sub     ebx, r9d
        cmp     ebx, 1
        je      .L39
        mov     r12, QWORD PTR [rsp-16]
        mov     r9d, r9d
        vmovddup        xmm0, xmm2
        add     r12, r9
        add     r9, r10
        vmovapd xmm7, XMMWORD PTR "c"[0+r12*8]
        vfmadd132pd     xmm0, xmm7, XMMWORD PTR "b"[0+r9*8]
        mov     r9d, ebx
        and     r9d, -2
        and     ebx, 1
        vmovapd XMMWORD PTR "c"[0+r12*8], xmm0
        je      .L40
        add     r11d, r9d
.L39:
        mov     rbx, QWORD PTR [rsp-40]
        movsxd  r11, r11d
        lea     r9, [rbx+r11]
        mov     ebx, DWORD PTR [rsp-32]
        vmovsd  xmm7, QWORD PTR "c"[0+r9*8]
        lea     rbx, [rbx+rbx*2]
        sal     rbx, 8
        add     rbx, r11
        vfmadd132sd     xmm2, xmm7, QWORD PTR "b"[0+rbx*8]
        vmovsd  QWORD PTR "c"[0+r9*8], xmm2
.L40:
        inc     rcx
        add     r10, 768
        cmp     r15d, ecx
        jg      .L41
.L37:
        inc     DWORD PTR [rsp-28]
        add     r8, 6144
        add     rax, 6144
        add     QWORD PTR [rsp-16], 768
        mov     ebx, DWORD PTR [rsp-28]
        cmp     ebx, r15d
        jne     .L30
        vzeroupper
.L62:
        lea     rsp, [rbp-40]
        pop     rbx
        pop     r12
        pop     r13
        pop     r14
        pop     r15
        pop     rbp
        ret
.L48:
        mov     r13d, 3
        xor     r9d, r9d
        xor     r10d, r10d
        jmp     .L42
.L36:
        inc     rcx
        cmp     esi, ecx
        jle     .L37
        mov     DWORD PTR [rsp-32], ecx
        vmovsd  xmm2, QWORD PTR "a"[r14+rcx*8]
        add     r10, 768
        jmp     .L38
.L47:
        xor     r9d, r9d
        xor     r11d, r11d
        jmp     .L34
"c":
        .zero   4718592
"b":
        .zero   4718592
"a":
        .zero   4718592
"n":
        .zero   4
