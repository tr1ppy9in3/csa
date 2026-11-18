|  | x86-64 | RISC-V |
| :--- | :--- | :--- |
| Стек в прологе | 264 байта (sub rsp, 264) | 288 байт (addi sp, sp, -288) |
| Сохранённые регистры | rbx, rbp, r12-r15 | ra, s0-s11 |
| Базовый случай (d <= 64) | cmp edi, 64; jle .L20 -> jmp base_matmul | ble s0, a0, .L20 -> tail base_matmul |
| malloc / free | 1 call malloc, 1 jmp free | 1 call malloc@plt, 1 tail free@plt |
| Рекурсивные вызовы | 7 call strassen_recursive | 7 call strassen_recursive |
| Эпилог | add rsp, 264 + jmp free | addi sp, sp, 288 + tail free@plt |
