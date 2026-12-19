"mul_ijk":
        sub     rsp, 32
        mov     QWORD PTR [rsp], rbx
        mov     ebx, DWORD PTR "n"[rip]
        test    ebx, ebx
        jle     .L1
        mov     QWORD PTR [rsp+8], rbp
        mov     eax, ebx
        mov     ebp, ebx
        mov     edi, OFFSET FLAT:"a"
        shr     ebp
        mov     QWORD PTR [rsp+24], r13
        lea     r13, [rax+rax*2]
        xor     r11d, r11d
        mov     r8, r13
        mov     QWORD PTR [rsp+16], r12
        mov     r12d, ebp
        mov     r10d, OFFSET FLAT:"c"
        sal     r8, 11
        sal     r13, 8
        add     ebp, ebp
        sal     r12, 4
.L3:
        cmp     ebx, 1
        je      .L11
.L9:
        lea     r9, [r12+r10]
        lea     rcx, "b"[r8]
        mov     rsi, r10
.L5:
        mov     rax, rcx
        mov     rdx, rdi
        pxor    xmm1, xmm1
        sub     rax, r8
.L4:
        movsd   xmm0, QWORD PTR [rdx]
        add     rax, 6144
        add     rdx, 8
        unpcklpd        xmm0, xmm0
        mulpd   xmm0, XMMWORD PTR [rax-6144]
        addpd   xmm1, xmm0
        cmp     rax, rcx
        jne     .L4
        movaps  XMMWORD PTR [rsi], xmm1
        add     rsi, 16
        lea     rcx, [rax+16]
        cmp     rsi, r9
        jne     .L5
        cmp     ebx, ebp
        je      .L6
        mov     esi, ebp
.L10:
        lea     rdx, [rsi+r13]
        lea     rax, "b"[0+rsi*8]
        pxor    xmm1, xmm1
        lea     rcx, "b"[0+rdx*8]
        mov     rdx, rdi
.L7:
        movsd   xmm0, QWORD PTR [rax]
        mulsd   xmm0, QWORD PTR [rdx]
        add     rax, 6144
        add     rdx, 8
        addsd   xmm1, xmm0
        cmp     rax, rcx
        jne     .L7
        mov     eax, r11d
        add     r11d, 1
        add     rdi, 6144
        add     r10, 6144
        lea     rax, [rax+rax*2]
        sal     rax, 8
        add     rax, rsi
        movsd   QWORD PTR "c"[0+rax*8], xmm1
        cmp     r11d, ebx
        jne     .L3
.L19:
        mov     rbp, QWORD PTR [rsp+8]
        mov     r12, QWORD PTR [rsp+16]
        mov     r13, QWORD PTR [rsp+24]
.L1:
        mov     rbx, QWORD PTR [rsp]
        add     rsp, 32
        ret
.L6:
        add     r11d, 1
        add     rdi, 6144
        add     r10, 6144
        cmp     ebx, r11d
        jne     .L9
        jmp     .L19
.L11:
        xor     esi, esi
        jmp     .L10
"mul_ikj":
        mov     r8d, DWORD PTR "n"[rip]
        test    r8d, r8d
        jle     .L34
        mov     r9d, r8d
        push    r14
        mov     edx, OFFSET FLAT:"c"
        xor     r10d, r10d
        shr     r9d
        push    r13
        mov     esi, r9d
        push    r12
        add     r9d, r9d
        push    rbp
        sal     rsi, 4
        xor     ebp, ebp
        push    rbx
        mov     ebx, r8d
.L23:
        mov     eax, ebp
        mov     ecx, OFFSET FLAT:"b"
        xor     edi, edi
        lea     r11, [rax+rax*2]
        sal     r11, 8
.L29:
        movsd   xmm2, QWORD PTR "a"[r10+rdi*8]
        mov     r14d, edi
        cmp     r8d, 1
        je      .L30
.L28:
        movapd  xmm1, xmm2
        xor     eax, eax
        unpcklpd        xmm1, xmm1
.L25:
        movapd  xmm0, XMMWORD PTR [rcx+rax]
        mulpd   xmm0, xmm1
        addpd   xmm0, XMMWORD PTR [rdx+rax]
        movaps  XMMWORD PTR [rdx+rax], xmm0
        add     rax, 16
        cmp     rsi, rax
        jne     .L25
        cmp     r9d, r8d
        je      .L26
        mov     r13d, r9d
.L24:
        mov     eax, r14d
        lea     r12, [r11+r13]
        add     rdi, 1
        add     rcx, 6144
        lea     rax, [rax+rax*2]
        sal     rax, 8
        add     rax, r13
        mulsd   xmm2, QWORD PTR "b"[0+rax*8]
        addsd   xmm2, QWORD PTR "c"[0+r12*8]
        movsd   QWORD PTR "c"[0+r12*8], xmm2
        cmp     rdi, rbx
        jne     .L29
.L27:
        add     ebp, 1
        add     rdx, 6144
        add     r10, 6144
        cmp     ebp, r8d
        jne     .L23
        pop     rbx
        pop     rbp
        pop     r12
        pop     r13
        pop     r14
        ret
.L26:
        add     rdi, 1
        cmp     rdi, rbx
        je      .L27
        movsd   xmm2, QWORD PTR "a"[r10+rdi*8]
        add     rcx, 6144
        mov     r14d, edi
        jmp     .L28
.L30:
        xor     r13d, r13d
        jmp     .L24
.L34:
        ret
"c":
        .zero   4718592
"b":
        .zero   4718592
"a":
        .zero   4718592
"n":
        .zero   4
