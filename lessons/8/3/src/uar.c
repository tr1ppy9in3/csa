#include <stdio.h>

__attribute__((noinline)) int *get_local(void) {
    int x = 42;
    int *p = &x;
    return p;
}

int main(void) {
    int *p = get_local();
    printf("*p = %d\n", *p);
    return 0;
}
