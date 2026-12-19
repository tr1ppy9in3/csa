max2:
        mv      a5,a1
        bge     a1,a0,.L2
        mv      a5,a0
.L2:
        sext.w  a0,a5
        ret
max3:
        mv      a5,a0
        bge     a0,a2,.L5
        mv      a5,a2
.L5:
        sext.w  t0,a5
        mv      a0,t0
        bge     t0,a1,.L6
        sext.w  a0,a1
.L6:
        ret
