	.file	"fp_examples.c"
	.intel_syntax noprefix
	.text
	.p2align 4
	.globl	f2c
	.type	f2c, @function
f2c:
.LFB23:
	.cfi_startproc
	endbr64
	subss	xmm0, DWORD PTR .LC0[rip]
	mulss	xmm0, DWORD PTR .LC1[rip]
	ret
	.cfi_endproc
.LFE23:
	.size	f2c, .-f2c
	.p2align 4
	.globl	sqrt_demo
	.type	sqrt_demo, @function
sqrt_demo:
.LFB24:
	.cfi_startproc
	endbr64
	pxor	xmm0, xmm0
	pxor	xmm1, xmm1
	cvtsi2ss	xmm0, edi
	comiss	xmm0, xmm1
	jb	.L4
	sqrtss	xmm0, xmm0
.L4:
	cvttss2si	eax, xmm0
	movss	DWORD PTR [rsi], xmm0
	mov	DWORD PTR [rdx], eax
	ret
	.cfi_endproc
.LFE24:
	.size	sqrt_demo, .-sqrt_demo
	.p2align 4
	.globl	e_const
	.type	e_const, @function
e_const:
.LFB25:
	.cfi_startproc
	endbr64
	movapd	xmm3, xmm0
	movsd	xmm0, QWORD PTR .LC3[rip]
	mov	eax, 1
	comisd	xmm0, xmm3
	movapd	xmm1, xmm0
	jb	.L7
	.p2align 5
	.p2align 4
	.p2align 3
.L10:
	pxor	xmm2, xmm2
	cvtsi2sd	xmm2, eax
	divsd	xmm0, xmm2
	add	eax, 1
	comisd	xmm0, xmm3
	addsd	xmm1, xmm0
	jnb	.L10
.L7:
	movapd	xmm0, xmm1
	ret
	.cfi_endproc
.LFE25:
	.size	e_const, .-e_const
	.p2align 4
	.globl	add_ld
	.type	add_ld, @function
add_ld:
.LFB26:
	.cfi_startproc
	endbr64
	fld	TBYTE PTR 8[rsp]
	fld	TBYTE PTR 24[rsp]
	faddp	st(1), st
	ret
	.cfi_endproc
.LFE26:
	.size	add_ld, .-add_ld
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC5:
	.string	"f2c(32)  = %.9g\n"
.LC8:
	.string	"f2c(212) = %.9g\n"
.LC10:
	.string	"f2c(-40) = %.9g\n"
	.section	.rodata.str1.8,"aMS",@progbits,1
	.align 8
.LC12:
	.string	"sqrt_demo(%d): dst = %.9g, idst = %d\n"
	.align 8
.LC16:
	.string	"e_const(%.0e) = %.17g (M_E = %.17g)\n"
	.section	.rodata.str1.1
.LC17:
	.string	"add_ld(1, 2) = %.21Lg\n"
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
.LFB27:
	.cfi_startproc
	endbr64
	push	rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	pxor	xmm0, xmm0
	mov	edi, 2
	lea	rsi, .LC5[rip]
	push	rbx
	.cfi_def_cfa_offset 24
	.cfi_offset 3, -24
	sub	rsp, 72
	.cfi_def_cfa_offset 96
	mov	rax, QWORD PTR fs:40
	mov	QWORD PTR 56[rsp], rax
	xor	eax, eax
	mov	eax, 1
	lea	rbx, 16[rsp]
	lea	rbp, 28[rsp]
	call	__printf_chk@PLT
	mov	edi, 2
	mov	eax, 1
	movsd	xmm0, QWORD PTR .LC7[rip]
	lea	rsi, .LC8[rip]
	call	__printf_chk@PLT
	mov	edi, 2
	mov	eax, 1
	movsd	xmm0, QWORD PTR .LC9[rip]
	lea	rsi, .LC10[rip]
	call	__printf_chk@PLT
	mov	rax, QWORD PTR .LC11[rip]
	mov	DWORD PTR 24[rsp], -1
	mov	QWORD PTR 16[rsp], rax
.L19:
	mov	edx, DWORD PTR [rbx]
	pxor	xmm0, xmm0
	pxor	xmm5, xmm5
	cvtsi2ss	xmm0, edx
	comiss	xmm0, xmm5
	jb	.L17
	sqrtss	xmm0, xmm0
.L17:
	cvttss2si	ecx, xmm0
	lea	rsi, .LC12[rip]
	mov	edi, 2
	mov	eax, 1
	add	rbx, 4
	cvtss2sd	xmm0, xmm0
	call	__printf_chk@PLT
	cmp	rbx, rbp
	jne	.L19
	mov	rax, QWORD PTR .LC14[rip]
	lea	rbx, 32[rsp]
	lea	rbp, 56[rsp]
	movapd	xmm0, XMMWORD PTR .LC13[rip]
	movsd	xmm4, QWORD PTR .LC3[rip]
	mov	QWORD PTR 48[rsp], rax
	movaps	XMMWORD PTR 32[rsp], xmm0
.L23:
	movsd	xmm3, QWORD PTR [rbx]
	movapd	xmm1, xmm4
	movapd	xmm0, xmm4
	mov	eax, 1
	comisd	xmm4, xmm3
	jb	.L20
	.p2align 5
	.p2align 4
	.p2align 3
.L22:
	pxor	xmm2, xmm2
	cvtsi2sd	xmm2, eax
	divsd	xmm0, xmm2
	add	eax, 1
	comisd	xmm0, xmm3
	addsd	xmm1, xmm0
	jnb	.L22
.L20:
	movsd	xmm2, QWORD PTR .LC15[rip]
	movapd	xmm0, xmm3
	mov	edi, 2
	lea	rsi, .LC16[rip]
	mov	eax, 3
	add	rbx, 8
	call	__printf_chk@PLT
	cmp	rbx, rbp
	movsd	xmm4, QWORD PTR .LC3[rip]
	jne	.L23
	fld	DWORD PTR .LC18[rip]
	lea	rsi, .LC17[rip]
	mov	edi, 2
	xor	eax, eax
	fstp	TBYTE PTR [rsp]
	push	QWORD PTR 8[rsp]
	.cfi_def_cfa_offset 104
	push	QWORD PTR 8[rsp]
	.cfi_def_cfa_offset 112
	call	__printf_chk@PLT
	pop	rax
	.cfi_def_cfa_offset 104
	pop	rdx
	.cfi_def_cfa_offset 96
	mov	rax, QWORD PTR 56[rsp]
	sub	rax, QWORD PTR fs:40
	jne	.L33
	add	rsp, 72
	.cfi_remember_state
	.cfi_def_cfa_offset 24
	xor	eax, eax
	pop	rbx
	.cfi_def_cfa_offset 16
	pop	rbp
	.cfi_def_cfa_offset 8
	ret
.L33:
	.cfi_restore_state
	call	__stack_chk_fail@PLT
	.cfi_endproc
.LFE27:
	.size	main, .-main
	.section	.rodata.cst4,"aM",@progbits,4
	.align 4
.LC0:
	.long	1107296256
	.align 4
.LC1:
	.long	1057896676
	.section	.rodata.cst8,"aM",@progbits,8
	.align 8
.LC3:
	.long	0
	.long	1072693248
	.align 8
.LC7:
	.long	536870912
	.long	1079574528
	.align 8
.LC9:
	.long	0
	.long	-1069285376
	.align 8
.LC11:
	.long	100
	.long	2
	.section	.rodata.cst16,"aM",@progbits,16
	.align 16
.LC13:
	.long	-1598689907
	.long	1051772663
	.long	-2127697391
	.long	1030854553
	.section	.rodata.cst8
	.align 8
.LC14:
	.long	-1747416644
	.long	1016910514
	.align 8
.LC15:
	.long	-1961601175
	.long	1074118410
	.section	.rodata.cst4
	.align 4
.LC18:
	.long	1077936128
	.ident	"GCC: (Ubuntu 15.2.0-16ubuntu1) 15.2.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	1f - 0f
	.long	4f - 1f
	.long	5
0:
	.string	"GNU"
1:
	.align 8
	.long	0xc0000002
	.long	3f - 2f
2:
	.long	0x3
3:
	.align 8
4:
