#include <stdio.h>

__attribute__((noinline)) int read_val(int *p) {
    int v = *p;
    if (p == NULL) {
        puts("p == NULL, return -1");
        return -1;
    }
    return v;
}

int main(void) {
    int x = 7;
    printf("read_val(&x) = %d\n", read_val(&x));
    printf("read_val(NULL) = %d\n", read_val(NULL));
    return 0;
}
