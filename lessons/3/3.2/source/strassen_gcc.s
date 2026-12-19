"base_matmul":
        test    edi, edi
        jle     .L17
        push    r15
        mov     r15d, edi
        push    r14
        mov     r14, r15
        push    r13
        push    r12
        mov     r12, r9
        push    rbp
        mov     rdi, r12
        lea     rbp, [0+r15*8]
        xor     r15d, r15d
        push    rbx
        mov     rbx, rsi
        sub     rsp, 24
        movsxd  r9, DWORD PTR [rsp+80]
        mov     DWORD PTR [rsp+12], r8d
        mov     QWORD PTR [rsp], rcx
        mov     DWORD PTR [rsp+8], edx
        lea     r13, [0+r9*8]
.L5:
        mov     rdx, rbp
        xor     esi, esi
        add     r15d, 1
        call    "memset"
        lea     rdi, [rax+r13]
        cmp     r14d, r15d
        jne     .L5
        movsxd  r10, DWORD PTR [rsp+8]
        movsxd  r11, DWORD PTR [rsp+12]
        mov     esi, r15d
        xor     ebp, ebp
        sal     rsi, 3
        sal     r10, 3
        add     rbx, rsi
        sal     r11, 3
.L4:
        mov     rdi, rbx
        mov     rdx, QWORD PTR [rsp]
        sub     rdi, rsi
.L8:
        movsd   xmm1, QWORD PTR [rdi]
        xor     eax, eax
.L7:
        movsd   xmm0, QWORD PTR [rdx+rax]
        mulsd   xmm0, xmm1
        addsd   xmm0, QWORD PTR [r12+rax]
        movsd   QWORD PTR [r12+rax], xmm0
        add     rax, 8
        cmp     rsi, rax
        jne     .L7
        add     rdi, 8
        add     rdx, r11
        cmp     rbx, rdi
        jne     .L8
        lea     eax, [rbp+1]
        add     rbx, r10
        add     r12, r13
        cmp     r15d, eax
        je      .L1
        mov     ebp, eax
        jmp     .L4
.L1:
        add     rsp, 24
        pop     rbx
        pop     rbp
        pop     r12
        pop     r13
        pop     r14
        pop     r15
        ret
.L17:
        ret
"strassen_recursive":
        sub     rsp, 264
        mov     eax, DWORD PTR [rsp+272]
        mov     QWORD PTR [rsp+216], rbx
        mov     ebx, edi
        mov     QWORD PTR [rsp+232], r12
        mov     r12, rcx
        mov     QWORD PTR [rsp+32], rsi
        mov     DWORD PTR [rsp+40], edx
        mov     DWORD PTR [rsp+24], r8d
        mov     QWORD PTR [rsp+80], r9
        mov     DWORD PTR [rsp+76], eax
        cmp     edi, 64
        jle     .L20
        mov     QWORD PTR [rsp+248], r14
        mov     r14d, edi
        sar     r14d
        mov     QWORD PTR [rsp+224], rbp
        mov     ebp, r14d
        mov     DWORD PTR [rsp+72], r14d
        imul    ebp, r14d
        lea     edi, [rbp+0+rbp*8]
        sal     rdi, 3
        call    "malloc"
        mov     QWORD PTR [rsp+16], rax
        mov     rdi, rax
        test    rax, rax
        je      .L69
        mov     edx, ebp
        mov     QWORD PTR [rsp+240], r13
        mov     r9d, DWORD PTR [rsp+40]
        sal     rdx, 3
        mov     QWORD PTR [rsp+256], r15
        lea     rax, [rax+rdx]
        mov     QWORD PTR [rsp+144], rdi
        lea     r10, [rdx+rax]
        mov     QWORD PTR [rsp+8], rax
        lea     r13, [rdx+r10]
        mov     QWORD PTR [rsp+160], rax
        lea     rax, [rdx+r13]
        mov     QWORD PTR [rsp+104], rax
        add     rax, rdx
        lea     r15, [rdx+rax]
        lea     rsi, [rdx+r15]
        lea     rcx, [rdx+rsi]
        mov     QWORD PTR [rsp+96], rsi
        mov     rsi, QWORD PTR [rsp+32]
        mov     QWORD PTR [rsp+176], rcx
        mov     ecx, r14d
        lea     rbx, [0+rcx*8]
        mov     QWORD PTR [rsp+112], rcx
        mov     r11, rcx
        lea     rdx, [rsi+rbx]
        mov     QWORD PTR [rsp+136], rsi
        mov     QWORD PTR [rsp+120], rdx
        mov     edx, r9d
        imul    edx, ecx
        movsxd  rdx, edx
        lea     r14, [rsi+rdx*8]
        add     rdx, rcx
        lea     r8, [rsi+rdx*8]
        lea     rdx, [r12+rbx]
        mov     QWORD PTR [rsp+128], rdx
        mov     edx, DWORD PTR [rsp+24]
        mov     QWORD PTR [rsp+88], r8
        imul    edx, ecx
        mov     QWORD PTR [rsp+152], r8
        movsxd  rdx, edx
        lea     rbp, [r12+rdx*8]
        add     rdx, rcx
        lea     rcx, [r12+rdx*8]
        movsxd  rdx, r9d
        lea     r9, [0+rdx*8]
        mov     QWORD PTR [rsp+64], rcx
        mov     rcx, rsi
        mov     rsi, r8
        mov     QWORD PTR [rsp+56], r9
        xor     r8d, r8d
.L21:
        xor     edx, edx
.L22:
        movsd   xmm0, QWORD PTR [rcx+rdx]
        addsd   xmm0, QWORD PTR [rsi+rdx]
        movsd   QWORD PTR [rdi+rdx], xmm0
        add     rdx, 8
        cmp     rbx, rdx
        jne     .L22
        add     r8d, 1
        add     rcx, r9
        add     rsi, r9
        add     rdi, rbx
        cmp     r11d, r8d
        jne     .L21
        movsxd  rdx, DWORD PTR [rsp+24]
        mov     rsi, QWORD PTR [rsp+64]
        mov     r11, r12
        mov     rcx, r12
        mov     QWORD PTR [rsp+184], rax
        mov     rdi, QWORD PTR [rsp+8]
        xor     r8d, r8d
        lea     r9, [0+rdx*8]
        mov     QWORD PTR [rsp+168], rsi
        mov     eax, DWORD PTR [rsp+72]
        mov     QWORD PTR [rsp+48], r9
.L23:
        xor     edx, edx
.L24:
        movsd   xmm0, QWORD PTR [rcx+rdx]
        addsd   xmm0, QWORD PTR [rsi+rdx]
        movsd   QWORD PTR [rdi+rdx], xmm0
        add     rdx, 8
        cmp     rbx, rdx
        jne     .L24
        add     r8d, 1
        add     rcx, r9
        add     rsi, r9
        add     rdi, rbx
        cmp     eax, r8d
        jne     .L23
        mov     QWORD PTR [rsp+200], r11
        sub     rsp, 8
        mov     r9, r10
        mov     edx, DWORD PTR [rsp+80]
        push    rdx
        mov     rcx, QWORD PTR [rsp+24]
        mov     r8d, edx
        mov     edi, edx
        mov     rsi, QWORD PTR [rsp+32]
        mov     QWORD PTR [rsp+208], r10
        mov     DWORD PTR [rsp+88], edx
        call    "strassen_recursive"
        pop     rcx
        pop     rsi
        mov     rcx, r14
        mov     rdi, QWORD PTR [rsp+16]
        mov     rsi, QWORD PTR [rsp+88]
        xor     r8d, r8d
        mov     r11, QWORD PTR [rsp+200]
        mov     eax, DWORD PTR [rsp+72]
        mov     r10, QWORD PTR [rsp+192]
        mov     r9, QWORD PTR [rsp+56]
.L26:
        xor     edx, edx
.L27:
        movsd   xmm0, QWORD PTR [rcx+rdx]
        addsd   xmm0, QWORD PTR [rsi+rdx]
        movsd   QWORD PTR [rdi+rdx], xmm0
        add     rdx, 8
        cmp     rbx, rdx
        jne     .L27
        add     r8d, 1
        add     rcx, r9
        add     rsi, r9
        add     rdi, rbx
        cmp     eax, r8d
        jne     .L26
        mov     QWORD PTR [rsp+200], r11
        sub     rsp, 8
        mov     r9, r13
        mov     rcx, r12
        mov     QWORD PTR [rsp+200], r10
        mov     edx, DWORD PTR [rsp+80]
        push    rdx
        mov     r8d, DWORD PTR [rsp+40]
        mov     edi, edx
        mov     rsi, QWORD PTR [rsp+32]
        mov     DWORD PTR [rsp+88], edx
        call    "strassen_recursive"
        mov     rcx, QWORD PTR [rsp+144]
        pop     rax
        xor     r8d, r8d
        pop     rdx
        mov     rdi, QWORD PTR [rsp+8]
        mov     rsi, QWORD PTR [rsp+64]
        mov     r11, QWORD PTR [rsp+200]
        mov     eax, DWORD PTR [rsp+72]
        mov     r10, QWORD PTR [rsp+192]
        mov     r9, QWORD PTR [rsp+48]
.L29:
        xor     edx, edx
.L30:
        movsd   xmm0, QWORD PTR [rcx+rdx]
        subsd   xmm0, QWORD PTR [rsi+rdx]
        movsd   QWORD PTR [rdi+rdx], xmm0
        add     rdx, 8
        cmp     rbx, rdx
        jne     .L30
        add     r8d, 1
        add     rcx, r9
        add     rsi, r9
        add     rdi, rbx
        cmp     eax, r8d
        jne     .L29
        mov     rax, QWORD PTR [rsp+184]
        mov     QWORD PTR [rsp+200], r11
        sub     rsp, 8
        mov     QWORD PTR [rsp+192], r10
        mov     QWORD PTR [rsp+200], rax
        mov     r8d, DWORD PTR [rsp+80]
        push    r8
        mov     r9, QWORD PTR [rsp+120]
        mov     edi, r8d
        mov     rcx, QWORD PTR [rsp+24]
        mov     rsi, QWORD PTR [rsp+48]
        mov     edx, DWORD PTR [rsp+56]
        mov     DWORD PTR [rsp+88], r8d
        call    "strassen_recursive"
        pop     r11
        pop     rax
        mov     rcx, rbp
        mov     rsi, QWORD PTR [rsp+8]
        mov     r9d, DWORD PTR [rsp+72]
        xor     edi, edi
        mov     r11, QWORD PTR [rsp+200]
        mov     rax, QWORD PTR [rsp+192]
        mov     r10, QWORD PTR [rsp+184]
        mov     r8, QWORD PTR [rsp+48]
.L32:
        xor     edx, edx
.L33:
        movsd   xmm0, QWORD PTR [rcx+rdx]
        subsd   xmm0, QWORD PTR [r12+rdx]
        movsd   QWORD PTR [rsi+rdx], xmm0
        add     rdx, 8
        cmp     rbx, rdx
        jne     .L33
        add     edi, 1
        add     rcx, r8
        add     r12, r8
        add     rsi, rbx
        cmp     r9d, edi
        jne     .L32
        mov     QWORD PTR [rsp+200], r11
        sub     rsp, 8
        mov     r9, rax
        mov     QWORD PTR [rsp+200], r10
        mov     r8d, DWORD PTR [rsp+80]
        push    r8
        mov     rcx, QWORD PTR [rsp+24]
        mov     edi, r8d
        mov     rsi, QWORD PTR [rsp+104]
        mov     edx, DWORD PTR [rsp+56]
        mov     QWORD PTR [rsp+200], rax
        mov     DWORD PTR [rsp+88], r8d
        call    "strassen_recursive"
        mov     r12, QWORD PTR [rsp+136]
        pop     r9
        xor     r8d, r8d
        pop     r10
        mov     rax, QWORD PTR [rsp+184]
        mov     rcx, QWORD PTR [rsp+32]
        mov     rdi, QWORD PTR [rsp+16]
        mov     rsi, r12
        mov     QWORD PTR [rsp+32], rax
        mov     r11, QWORD PTR [rsp+200]
        mov     eax, DWORD PTR [rsp+72]
        mov     r10, QWORD PTR [rsp+192]
        mov     r9, QWORD PTR [rsp+56]
.L35:
        xor     edx, edx
.L36:
        movsd   xmm0, QWORD PTR [rcx+rdx]
        addsd   xmm0, QWORD PTR [rsi+rdx]
        movsd   QWORD PTR [rdi+rdx], xmm0
        add     rdx, 8
        cmp     rbx, rdx
        jne     .L36
        add     r8d, 1
        add     rcx, r9
        add     rsi, r9
        add     rdi, rbx
        cmp     eax, r8d
        jne     .L35
        mov     rax, QWORD PTR [rsp+32]
        mov     QWORD PTR [rsp+88], r11
        sub     rsp, 8
        mov     r9, r15
        mov     QWORD PTR [rsp+40], r10
        mov     QWORD PTR [rsp+48], rax
        mov     edx, DWORD PTR [rsp+80]
        push    rdx
        mov     rcx, QWORD PTR [rsp+80]
        mov     edi, edx
        mov     rsi, QWORD PTR [rsp+32]
        mov     r8d, DWORD PTR [rsp+40]
        mov     DWORD PTR [rsp+88], edx
        call    "strassen_recursive"
        pop     rdi
        pop     r8
        xor     esi, esi
        mov     rcx, QWORD PTR [rsp+16]
        mov     r9d, DWORD PTR [rsp+72]
        mov     rdi, QWORD PTR [rsp+136]
        mov     r11, QWORD PTR [rsp+88]
        mov     rax, QWORD PTR [rsp+40]
        mov     r10, QWORD PTR [rsp+32]
        mov     r8, QWORD PTR [rsp+56]
.L38:
        xor     edx, edx
.L39:
        movsd   xmm0, QWORD PTR [r14+rdx]
        subsd   xmm0, QWORD PTR [rdi+rdx]
        movsd   QWORD PTR [rcx+rdx], xmm0
        add     rdx, 8
        cmp     rbx, rdx
        jne     .L39
        add     esi, 1
        add     r14, r8
        add     rdi, r8
        add     rcx, rbx
        cmp     r9d, esi
        jne     .L38
        mov     rcx, QWORD PTR [rsp+8]
        mov     r9d, DWORD PTR [rsp+72]
        xor     esi, esi
        mov     rdi, QWORD PTR [rsp+128]
        mov     r8, QWORD PTR [rsp+48]
.L40:
        xor     edx, edx
.L41:
        movsd   xmm0, QWORD PTR [r11+rdx]
        addsd   xmm0, QWORD PTR [rdi+rdx]
        movsd   QWORD PTR [rcx+rdx], xmm0
        add     rdx, 8
        cmp     rbx, rdx
        jne     .L41
        add     esi, 1
        add     r11, r8
        add     rdi, r8
        add     rcx, rbx
        cmp     r9d, esi
        jne     .L40
        mov     QWORD PTR [rsp+32], r10
        sub     rsp, 8
        mov     QWORD PTR [rsp+32], rax
        mov     r14d, DWORD PTR [rsp+80]
        push    r14
        mov     r9, QWORD PTR [rsp+112]
        mov     r8d, r14d
        mov     edi, r14d
        mov     rcx, QWORD PTR [rsp+24]
        mov     rsi, QWORD PTR [rsp+32]
        mov     edx, r14d
        call    "strassen_recursive"
        pop     rcx
        pop     rsi
        xor     ecx, ecx
        mov     rsi, QWORD PTR [rsp+144]
        mov     rdi, QWORD PTR [rsp+152]
        mov     r9d, r14d
        mov     rax, QWORD PTR [rsp+24]
        mov     r10, QWORD PTR [rsp+32]
        mov     r8, QWORD PTR [rsp+56]
.L43:
        xor     edx, edx
.L44:
        movsd   xmm0, QWORD PTR [r12+rdx]
        subsd   xmm0, QWORD PTR [rdi+rdx]
        movsd   QWORD PTR [rsi+rdx], xmm0
        add     rdx, 8
        cmp     rbx, rdx
        jne     .L44
        add     ecx, 1
        add     r12, r8
        add     rdi, r8
        add     rsi, rbx
        cmp     r9d, ecx
        jne     .L43
        mov     r9d, DWORD PTR [rsp+72]
        mov     rsi, QWORD PTR [rsp+160]
        xor     ecx, ecx
        mov     rdi, QWORD PTR [rsp+168]
        mov     r8, QWORD PTR [rsp+48]
.L45:
        xor     edx, edx
.L46:
        movsd   xmm0, QWORD PTR [rbp+0+rdx]
        addsd   xmm0, QWORD PTR [rdi+rdx]
        movsd   QWORD PTR [rsi+rdx], xmm0
        add     rdx, 8
        cmp     rbx, rdx
        jne     .L46
        add     ecx, 1
        add     rbp, r8
        add     rdi, r8
        add     rsi, rbx
        cmp     r9d, ecx
        jne     .L45
        mov     QWORD PTR [rsp+24], rax
        sub     rsp, 8
        mov     QWORD PTR [rsp+40], r10
        mov     ebp, DWORD PTR [rsp+80]
        push    rbp
        mov     r14, QWORD PTR [rsp+192]
        mov     r8d, ebp
        mov     edx, ebp
        mov     rcx, QWORD PTR [rsp+24]
        mov     rsi, QWORD PTR [rsp+32]
        mov     edi, ebp
        mov     r9, r14
        call    "strassen_recursive"
        movsxd  r9, DWORD PTR [rsp+92]
        mov     rcx, QWORD PTR [rsp+96]
        xor     r11d, r11d
        mov     rax, r9
        lea     r8, [rcx+rbx]
        sal     r9, 3
        imul    eax, ebp
        movsxd  rdx, eax
        mov     rax, QWORD PTR [rsp+128]
        lea     rdi, [rcx+rdx*8]
        add     rdx, rax
        pop     rax
        lea     rsi, [rcx+rdx*8]
        pop     rdx
        mov     rbp, QWORD PTR [rsp+96]
        mov     r12, QWORD PTR [rsp+104]
        mov     rax, QWORD PTR [rsp+24]
        mov     r10, QWORD PTR [rsp+32]
.L48:
        xor     edx, edx
.L49:
        movsd   xmm0, QWORD PTR [r10+rdx]
        movsd   xmm2, QWORD PTR [rax+rdx]
        movsd   xmm3, QWORD PTR [r15+rdx]
        movapd  xmm1, xmm0
        addsd   xmm1, xmm2
        subsd   xmm1, xmm3
        addsd   xmm1, QWORD PTR [r14+rdx]
        movsd   QWORD PTR [rcx+rdx], xmm1
        movsd   xmm1, QWORD PTR [r12+rdx]
        addsd   xmm3, xmm1
        movsd   QWORD PTR [r8+rdx], xmm3
        movsd   xmm3, QWORD PTR [r13+0+rdx]
        subsd   xmm0, xmm3
        addsd   xmm2, xmm3
        addsd   xmm0, xmm1
        addsd   xmm0, QWORD PTR [rbp+0+rdx]
        movsd   QWORD PTR [rdi+rdx], xmm2
        movsd   QWORD PTR [rsi+rdx], xmm0
        add     rdx, 8
        cmp     rbx, rdx
        jne     .L49
        add     r11d, 1
        add     r10, rbx
        add     rax, rbx
        add     r15, rbx
        add     r14, rbx
        add     rcx, r9
        add     r12, rbx
        add     r8, r9
        add     r13, rbx
        add     rdi, r9
        add     rbp, rbx
        add     rsi, r9
        cmp     DWORD PTR [rsp+72], r11d
        jne     .L48
        mov     rdi, QWORD PTR [rsp+16]
        mov     rbp, QWORD PTR [rsp+224]
        mov     r13, QWORD PTR [rsp+240]
        mov     r14, QWORD PTR [rsp+248]
        mov     r15, QWORD PTR [rsp+256]
        mov     rbx, QWORD PTR [rsp+216]
        mov     r12, QWORD PTR [rsp+232]
        add     rsp, 264
        jmp     "free"
.L69:
        mov     rbp, QWORD PTR [rsp+224]
        mov     r14, QWORD PTR [rsp+248]
.L20:
        mov     eax, DWORD PTR [rsp+76]
        mov     r9, QWORD PTR [rsp+80]
        mov     rcx, r12
        mov     edi, ebx
        mov     r8d, DWORD PTR [rsp+24]
        mov     edx, DWORD PTR [rsp+40]
        mov     rsi, QWORD PTR [rsp+32]
        mov     rbx, QWORD PTR [rsp+216]
        mov     DWORD PTR [rsp+272], eax
        mov     r12, QWORD PTR [rsp+232]
        add     rsp, 264
        jmp     "base_matmul"
