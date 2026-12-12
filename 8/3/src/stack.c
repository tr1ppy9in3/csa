int main(int argc, char **argv) {
    (void)argv;
    int local[100];
    for (int i = 0; i < 100; i++) local[i] = i;
    return local[argc + 100];
}
