#include <cstdio>
#include <thread>

volatile bool ready = false;
volatile bool done = false;
int data = 0;

int main() {
    std::thread waiter([] {
        while (!ready) {}
        std::printf("waiter: data = %d\n", data);
        done = true;
    });
    std::thread setter([] {
        data = 42;
        ready = true;
        while (!done) {}
    });
    waiter.join();
    setter.join();
    return 0;
}
