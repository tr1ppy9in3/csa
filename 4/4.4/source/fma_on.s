	.file	"main.c"
	.intel_syntax noprefix
	.text
	.p2align 4
	.globl	fma_test
	.type	fma_test, @function
fma_test:
.LFB23:
	.cfi_startproc
	endbr64
	vfmadd132ss	xmm0, xmm2, xmm1
	ret
	.cfi_endproc
.LFE23:
	.size	fma_test, .-fma_test
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC3:
	.string	"a * b + c = %.9g (%a)\n"
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
.LFB24:
	.cfi_startproc
	endbr64
	sub	rsp, 24
	.cfi_def_cfa_offset 32
	mov	edi, 2
	mov	eax, 2
	vmovss	xmm0, DWORD PTR .LC0[rip]
	lea	rsi, .LC3[rip]
	vmovss	DWORD PTR 4[rsp], xmm0
	vmovss	xmm0, DWORD PTR .LC1[rip]
	vmovss	DWORD PTR 8[rsp], xmm0
	vmovss	xmm0, DWORD PTR .LC2[rip]
	vmovss	DWORD PTR 12[rsp], xmm0
	vmovss	xmm0, DWORD PTR 12[rsp]
	vmovss	xmm1, DWORD PTR 8[rsp]
	vmovss	xmm2, DWORD PTR 4[rsp]
	vfmadd132ss	xmm1, xmm0, xmm2
	vcvtss2sd	xmm1, xmm1, xmm1
	vmovapd	xmm0, xmm1
	call	__printf_chk@PLT
	xor	eax, eax
	add	rsp, 24
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE24:
	.size	main, .-main
	.section	.rodata.cst4,"aM",@progbits,4
	.align 4
.LC0:
	.long	1065353217
	.align 4
.LC1:
	.long	1065353214
	.align 4
.LC2:
	.long	-1082130432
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
