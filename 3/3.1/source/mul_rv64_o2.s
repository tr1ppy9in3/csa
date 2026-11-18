mul_ijk:
        lw      a5,.LANCHOR0
        ble     a5,zero,.L1
        slli    t3,a5,1
        add     t3,t3,a5
        slli    t3,t3,11
        lla     a4,b
        slli    a5,a5,3
        lla     a6,a
        li      a2,8192
        add     t4,a6,t3
        add     a7,a5,a4
        add     t3,a4,t3
        addi    a2,a2,-2048
        lla     t1,c
.L3:
        mv      a3,t3
        lla     a1,b
        mv      a0,t1
.L6:
        fmv.d.x fa5,zero
        mv      a5,a1
        mv      a4,a6
.L4:
        fld     fa3,0(a4)
        fld     fa4,0(a5)
        add     a5,a5,a2
        addi    a4,a4,8
        fmadd.d fa5,fa3,fa4,fa5
        bne     a5,a3,.L4
        fsd     fa5,0(a0)
        addi    a1,a1,8
        addi    a0,a0,8
        addi    a3,a5,8
        bne     a1,a7,.L6
        add     a6,a6,a2
        add     t1,t1,a2
        bne     a6,t4,.L3
.L1:
        ret
mul_ikj:
        lw      a5,.LANCHOR0
        ble     a5,zero,.L9
        slli    a4,a5,1
        add     a4,a4,a5
        slli    a4,a4,11
        slli    a5,a5,3
        lla     t1,a
        lla     a7,b
        lla     a6,c
        li      a0,8192
        add     t3,t1,a4
        add     a7,a7,a4
        add     a3,a5,a6
        addi    a0,a0,-2048
.L11:
        lla     a2,b
        mv      a1,t1
.L13:
        fld     fa3,0(a1)
        mv      a4,a2
        mv      a5,a6
.L12:
        fld     fa4,0(a5)
        fld     fa5,0(a4)
        addi    a5,a5,8
        addi    a4,a4,8
        fmadd.d fa5,fa5,fa3,fa4
        fsd     fa5,-8(a5)
        bne     a5,a3,.L12
        add     a2,a2,a0
        addi    a1,a1,8
        bne     a2,a7,.L13
        add     t1,t1,a0
        add     a6,a6,a0
        add     a3,a3,a0
        bne     t1,t3,.L11
.L9:
        ret
        .set    .LANCHOR0,. + 0
n:
        .zero   4
        .zero   4
c:
        .zero   4718592
b:
        .zero   4718592
a:
        .zero   4718592
