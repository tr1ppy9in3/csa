#include <stdio.h>
#include <math.h>

float sum_forward(int n) {
    float s = 0.0f;
    for (int k = 1; k <= n; k++) {
        s += 1.0f / (float)k;
    }
    return s;
}

float sum_backward(int n) {
    float s = 0.0f;
    for (int k = n; k >= 1; k--) {
        s += 1.0f / (float)k;
    }
    return s;
}

float sum_pairwise(int l, int r) {
    if (l == r) {
        return 1.0f / (float)l;
    }
    int mid = l + (r - l) / 2;
    return sum_pairwise(l, mid) + sum_pairwise(mid + 1, r);
}

float sum_kahan(int n) {
    float s = 0.0f;
    float c = 0.0f;
    for (int k = 1; k <= n; k++) {
        float y = (1.0f / (float)k) - c;
        float t = s + y;
        c = (t - s) - y;
        s = t;
    }
    return s;
}

static void print_res(const char *name, float val, double exact) {
    double diff = fabs((double)val - exact);
    double rel_err = (diff / exact) * 100.0;
    printf("%-20s: %.6f (разница: %+.6f, ошибка: %.4f%%)\n",
           name, val, (double)val - exact, rel_err);
}

int main(void) {
    const int N = 10000000;
    double exact = 0.0;
    for (int k = 1; k <= N; k++) {
        exact += 1.0 / (double)k;
    }

    printf("Эталон (double)     : %.6f\n", exact);
    printf("--------------------------------------------------\n");

    print_res("1. Вперед (1 -> N)", sum_forward(N), exact);
    print_res("2. Назад (N -> 1)",  sum_backward(N), exact);
    print_res("3. Попарно",         sum_pairwise(1, N), exact);
    print_res("4. Метод Кэхэна",    sum_kahan(N), exact);

    return 0;
}
