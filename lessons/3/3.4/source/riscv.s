sum:
        // ПРОЛОГ
        ble     a1,zero,.L4 // n <= 0
        slli    a1,a1,3 // a1 = n * 8
        mv      a5,a0 // a5 = a
        add     a1,a0,a1 // a1 = a + n * 8
        li      a0,0 // s = 0
.L3:
        // ЦИКЛ
        ld      a4,0(a5) // чтение a[i]
        addi    a5,a5,8 // к long
        add     a0,a0,a4 // s += a[i]
        bne     a5,a1,.L3 // пока p!=end, прыжок в l3
        // ЭПИЛОГ
        ret
.L4:
        // ветка для n <= 0
        li      a0,0 // s = 0
        ret
