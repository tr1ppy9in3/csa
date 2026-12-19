f:
        // ПРОЛОГ
        addi    sp,sp,-48 // отрезается 48 байт от стека
        sd      ra,40(sp) // сохранение адрес возврата ra
        sd      s0,32(sp)
        addi    s0,sp,48
        sd      a0,-40(s0)
        sd      zero,-24(s0)
        sd      zero,-32(s0)
        j       .L2
.L3:
        // ТЕЛО ЦИКЛА
        ld      a5,-32(s0)
        mul     a5,a5,a5
        ld      a4,-24(s0)
        add     a5,a4,a5
        sd      a5,-24(s0)
        ld      a5,-32(s0)
        addi    a5,a5,1
        sd      a5,-32(s0)
.L2:
        // ПРОВЕРКА УСЛОВИЯ ЦИКЛА
        ld      a4,-32(s0)
        ld      a5,-40(s0)
        blt     a4,a5,.L3
        // ЭПИЛОГ
        ld      a5,-24(s0)
        mv      a0,a5
        ld      ra,40(sp)
        ld      s0,32(sp)
        addi    sp,sp,48
        jr      ra // ret
