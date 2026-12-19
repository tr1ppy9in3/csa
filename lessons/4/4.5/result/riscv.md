### f2c

flw     fa4,.LC0,a5      # 32.0f 
flw     fa5,.LC1,a5      # 5.0f/9.0f 
fsub.s  fa0,fa0,fa4      # fahr - 32.0f
fmul.s  fa0,fa0,fa5      # * (5.0f / 9.0f)

### sqrt_demo

fcvt.s.w fa5,a0          # int -> float
fmv.s.x  fa4,zero        # 0.0f
fge.s    a5,fa5,fa4      # x >= 0.0f
beq      a5,zero,.L4     # пропуск sqrt при x < 0
fsqrt.s  fa5,fa5         # sqrtf(x)
.L4:
fcvt.w.s a5,fa5,rtz      # float -> int 

### e_const

fdiv.d   fa5,fa5,fa4     # term /= n
fle.d    a4,fa0,fa5      # term >= eps
fadd.d   fa3,fa3,fa5     # e += term

### add_ld

fld     TBYTE PTR 8[rsp]     # загрузка 80-битного a
fld     TBYTE PTR 24[rsp]    # загрузка b на st(0)
faddp   st(1), st            #  st(1) += st(0)
ret                          # возврат результата
