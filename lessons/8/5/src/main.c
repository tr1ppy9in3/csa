#include <stdio.h>
#include <stdlib.h>

void fill(int *p, int n);

int main(void) {
    int n = 10;
    int *p = malloc(n * sizeof(int));
    fill(p, n);
    printf("p[9] = %d\n", p[9]);
    free(p);
    return 0;
}
