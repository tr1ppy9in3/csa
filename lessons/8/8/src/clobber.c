#include <stdio.h>

__attribute__((noinline)) int write_no_clobber(void) {
    int x = 1;
    int *px = &x;
    __asm__ volatile("movl $42, (%0)" : : "r"(px));
    return x;
}

__attribute__((noinline)) int write_clobber(void) {
    int x = 1;
    int *px = &x;
    __asm__ volatile("movl $42, (%0)" : : "r"(px) : "memory");
    return x;
}

int main(void) {
    printf("без \"memory\": %d\n", write_no_clobber());
    printf("с \"memory\":   %d\n", write_clobber());
    return 0;
}
