#include <iostream>
#include <time.h>

int main() {
    int repetitions = 10'000'000;
    int result = 1;

    clock_t start = clock();

    for (int i = 0; i < repetitions; ++i) {
        result = 1;
        for (int factor = 1; factor <= 10; ++factor) {
            result *= factor;
        }
    }

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;


    std::cout << "10! = " << result << '\n';
    std::cout << "execution time: " << seconds << '\n';
}
