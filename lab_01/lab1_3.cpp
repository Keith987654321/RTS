#include <chrono>
#include <functional>
#include <iostream>
#include <thread>

void Func(int& result) {
    constexpr int repetitions = 10'000'000;
    for (int i = 0; i < repetitions; ++i) {
        int factorial = 1;
        for (int factor = 1; factor <= 10; ++factor) {
            factorial *= factor;
        }
        result = factorial;
    }
}

int main() {
    using Clock = std::chrono::high_resolution_clock;
    auto programStart = Clock::now();
    int firstResult = 0;
    int secondResult = 0;

    auto parallelStart = Clock::now();
    std::thread thread1(Func, std::ref(firstResult));
    std::thread thread2(Func, std::ref(secondResult));
    thread1.join();
    thread2.join();
    auto parallelEnd = Clock::now();
    double parallelSeconds =
        std::chrono::duration<double>(parallelEnd - parallelStart).count();

    std::cout << "Parallel results: " << firstResult << ", " << secondResult << '\n';

    auto sequentialStart = Clock::now();
    Func(firstResult);
    Func(secondResult);
    auto sequentialEnd = Clock::now();
    double sequentialSeconds =
        std::chrono::duration<double>(sequentialEnd - sequentialStart).count();

    std::cout << "Sequential results: " << firstResult << ", " << secondResult << '\n';
    std::cout << "Parallel time: " << parallelSeconds << " s\n";
    std::cout << "Sequential time: " << sequentialSeconds << " s\n";
    std::cout << "Parallel speedup: " << sequentialSeconds / parallelSeconds << "x\n";

    const double totalSeconds =
        std::chrono::duration<double>(Clock::now() - programStart).count();
    std::cout << "Total program time: " << totalSeconds << " s\n";
}
