#include <cstdio>

__attribute__((noinline)) int half_plain(int x) {
    return x / 2;
}

__attribute__((noinline)) int half(int x) {
    [[assume(x >= 0)]];
    return x / 2;
}

int main() {
    volatile int v = -1;
    std::printf("half_plain(-1) = %d\n", half_plain(v));
    std::printf("half(-1)       = %d\n", half(v));
    return 0;
}
