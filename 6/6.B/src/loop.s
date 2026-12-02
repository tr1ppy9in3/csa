# LLVM-MCA-BEGIN sum_k8
.p2align 4
.type	sum_k8, @function
sum_k8:
	cmpq	$7, %rsi
	jbe	.L32
	leaq	-8(%rsi), %rcx
	vxorps	%xmm7, %xmm7, %xmm7
	movq	%rdi, %rax
	vmovaps	%xmm7, %xmm3
	vmovaps	%xmm7, %xmm6
	vmovaps	%xmm7, %xmm1
	movq	%rcx, %rdx
	vmovaps	%xmm7, %xmm5
	shrq	$3, %rdx
	vmovaps	%xmm7, %xmm2
	vmovaps	%xmm7, %xmm4
	salq	$5, %rdx
	vmovaps	%xmm7, %xmm0
	leaq	32(%rdi,%rdx), %rdx
.L29:
	vaddss	(%rax), %xmm0, %xmm0
	vaddss	4(%rax), %xmm4, %xmm4
	addq	$32, %rax
	vaddss	-24(%rax), %xmm2, %xmm2
	vaddss	-20(%rax), %xmm5, %xmm5
	vaddss	-16(%rax), %xmm1, %xmm1
	vaddss	-12(%rax), %xmm6, %xmm6
	vaddss	-8(%rax), %xmm3, %xmm3
	vaddss	-4(%rax), %xmm7, %xmm7
	cmpq	%rax, %rdx
	jne	.L29
.L32:
	ret
# LLVM-MCA-END sum_k8
