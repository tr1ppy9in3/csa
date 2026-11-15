#include <stdio.h>

float fma_test(float a, float b, float c) {
    return a * b + c;
}

int main(void) {
    volatile float a = 1.0f + 0x1p-23f;
    volatile float b = 1.0f - 0x1p-23f;
    volatile float c = -1.0f;

    float res = fma_test(a, b, c);
    printf("a * b + c = %.9g (%a)\n", res, res);
    return 0;
}
