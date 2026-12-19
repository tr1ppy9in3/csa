	.file	"fp_examples.c"
	.option pic
	.attribute arch, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zca1p0_zcd1p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
	.align	1
	.globl	f2c
	.type	f2c, @function
f2c:
.LFB23:
	.cfi_startproc
	flw	fa4,.LC0,a5
	flw	fa5,.LC1,a5
	fsub.s	fa0,fa0,fa4
	fmul.s	fa0,fa0,fa5
	ret
	.cfi_endproc
.LFE23:
	.size	f2c, .-f2c
	.align	1
	.globl	sqrt_demo
	.type	sqrt_demo, @function
sqrt_demo:
.LFB24:
	.cfi_startproc
	fcvt.s.w	fa5,a0
	fmv.s.x	fa4,zero
	fge.s	a5,fa5,fa4
	beq	a5,zero,.L4
	fsqrt.s	fa5,fa5
.L4:
	fcvt.w.s a5,fa5,rtz
	fsw	fa5,0(a1)
	sw	a5,0(a2)
	ret
	.cfi_endproc
.LFE24:
	.size	sqrt_demo, .-sqrt_demo
	.align	1
	.globl	e_const
	.type	e_const, @function
e_const:
.LFB25:
	.cfi_startproc
	fld	fa5,.LC2,a5
	li	a5,1
	fle.d	a4,fa0,fa5
	fmv.d	fa3,fa5
	beq	a4,zero,.L7
.L10:
	fcvt.d.w	fa4,a5
	addiw	a5,a5,1
	fdiv.d	fa5,fa5,fa4
	fle.d	a4,fa0,fa5
	fadd.d	fa3,fa3,fa5
	bne	a4,zero,.L10
.L7:
	fmv.d	fa0,fa3
	ret
	.cfi_endproc
.LFE25:
	.size	e_const, .-e_const
	.align	1
	.globl	add_ld
	.type	add_ld, @function
add_ld:
.LFB26:
	.cfi_startproc
	addi	sp,sp,-16
	.cfi_def_cfa_offset 16
	sd	ra,8(sp)
	.cfi_offset 1, -8
	call	__addtf3@plt
	ld	ra,8(sp)
	.cfi_restore 1
	addi	sp,sp,16
	.cfi_def_cfa_offset 0
	jr	ra
	.cfi_endproc
.LFE26:
	.size	add_ld, .-add_ld
	.section	.rodata.str1.8,"aMS",@progbits,1
	.align	3
.LC3:
	.string	"f2c(32)  = %.9g\n"
	.align	3
.LC5:
	.string	"f2c(212) = %.9g\n"
	.align	3
.LC7:
	.string	"f2c(-40) = %.9g\n"
	.align	3
.LC8:
	.string	"sqrt_demo(%d): dst = %.9g, idst = %d\n"
	.align	3
.LC13:
	.string	"e_const(%.0e) = %.17g (M_E = %.17g)\n"
	.align	3
.LC15:
	.string	"add_ld(1, 2) = %.21Lg\n"
	.section	.text.startup,"ax",@progbits
	.align	1
	.globl	main
	.type	main, @function
main:
.LFB27:
	.cfi_startproc
	addi	sp,sp,-96
	.cfi_def_cfa_offset 96
	sd	s2,64(sp)
	.cfi_offset 18, -32
	la	s2,__stack_chk_guard
	ld	a5, 0(s2)
	sd	a5, 40(sp)
	li	a5, 0
	mv	a2,zero
	lla	a1,.LC3
	li	a0,2
	sd	ra,88(sp)
	sd	s0,80(sp)
	sd	s1,72(sp)
	fsd	fs0,56(sp)
	fsd	fs1,48(sp)
	.cfi_offset 1, -8
	.cfi_offset 8, -16
	.cfi_offset 9, -24
	.cfi_offset 40, -40
	.cfi_offset 41, -48
	call	__printf_chk@plt
	ld	a2,.LC4
	lla	a1,.LC5
	li	a0,2
	call	__printf_chk@plt
	ld	a2,.LC6
	lla	a1,.LC7
	li	a0,2
	call	__printf_chk@plt
	li	a5,1
	slli	a5,a5,33
	addi	a5,a5,100
	fmv.s.x	fs0,zero
	sd	a5,0(sp)
	li	a5,-1
	sw	a5,8(sp)
	mv	s0,sp
	addi	s1,sp,12
.L22:
	lw	a2,0(s0)
	fcvt.s.w	fa5,a2
	fge.s	a5,fa5,fs0
	beq	a5,zero,.L20
	fsqrt.s	fa5,fa5
.L20:
	fcvt.w.s a4,fa5,rtz
	fcvt.d.s	fa5,fa5
	lla	a1,.LC8
	li	a0,2
	fmv.x.d	a3,fa5
	addi	s0,s0,4
	call	__printf_chk@plt
	bne	s1,s0,.L22
	fld	fa3,.LC9,a5
	fld	fa4,.LC10,a5
	fld	fa5,.LC11,a5
	fld	fs0,.LC2,a5
	fld	fs1,.LC12,a5
	fsd	fa3,16(sp)
	fsd	fa4,24(sp)
	fsd	fa5,32(sp)
	addi	s0,sp,16
	addi	s1,sp,40
.L26:
	fld	fa2,0(s0)
	fmv.d	fa3,fs0
	fmv.d	fa5,fs0
	fle.d	a4,fa2,fs0
	li	a5,1
	beq	a4,zero,.L23
.L25:
	fcvt.d.w	fa4,a5
	addiw	a5,a5,1
	fdiv.d	fa5,fa5,fa4
	fle.d	a4,fa2,fa5
	fadd.d	fa3,fa3,fa5
	bne	a4,zero,.L25
.L23:
	fmv.x.d	a4,fs1
	fmv.x.d	a3,fa3
	fmv.x.d	a2,fa2
	lla	a1,.LC13
	li	a0,2
	addi	s0,s0,8
	call	__printf_chk@plt
	bne	s0,s1,.L26
	lla	a5,.LC14
	ld	a2,0(a5)
	ld	a3,8(a5)
	lla	a1,.LC15
	li	a0,2
	call	__printf_chk@plt
	ld	a4, 40(sp)
	ld	a5, 0(s2)
	xor	a5, a4, a5
	li	a4, 0
	bne	a5,zero,.L38
	ld	ra,88(sp)
	.cfi_remember_state
	.cfi_restore 1
	ld	s0,80(sp)
	.cfi_restore 8
	ld	s1,72(sp)
	.cfi_restore 9
	ld	s2,64(sp)
	.cfi_restore 18
	fld	fs0,56(sp)
	.cfi_restore 40
	fld	fs1,48(sp)
	.cfi_restore 41
	li	a0,0
	addi	sp,sp,96
	.cfi_def_cfa_offset 0
	jr	ra
.L38:
	.cfi_restore_state
	call	__stack_chk_fail@plt
	.cfi_endproc
.LFE27:
	.size	main, .-main
	.section	.rodata.cst4,"aM",@progbits,4
	.align	2
.LC0:
	.word	1107296256
	.align	2
.LC1:
	.word	1057896676
	.section	.rodata.cst8,"aM",@progbits,8
	.align	3
.LC2:
	.word	0
	.word	1072693248
	.align	3
.LC4:
	.word	536870912
	.word	1079574528
	.align	3
.LC6:
	.word	0
	.word	-1069285376
	.align	3
.LC9:
	.word	-1598689907
	.word	1051772663
	.align	3
.LC10:
	.word	-2127697391
	.word	1030854553
	.align	3
.LC11:
	.word	-1747416644
	.word	1016910514
	.align	3
.LC12:
	.word	-1961601175
	.word	1074118410
	.section	.rodata.cst16,"aM",@progbits,16
	.align	4
.LC14:
	.word	0
	.word	0
	.word	0
	.word	1073774592
	.globl	__addtf3
	.ident	"GCC: (Ubuntu 15.2.0-16ubuntu1) 15.2.0"
	.section	.note.GNU-stack,"",@progbits
