#include <coroutine>
#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <iomanip>

struct promise_type {
    int current_value = 0;

    auto get_return_object() {
        return std::coroutine_handle<promise_type>::from_promise(*this);
    }

    std::suspend_always initial_suspend() { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}

    std::suspend_always yield_value(int value) {
        current_value = value;
        return {};
    }
};

struct task {
    std::coroutine_handle<promise_type> handle;

    task(std::coroutine_handle<promise_type> h) : handle(h) {}

    ~task() {
        if (handle) {
            handle.destroy();
        }
    }

    void resume() { handle.resume(); }
    bool done() const { return handle.done(); }
    int get_value() const { return handle.promise().current_value; }
};

namespace std {
    template<>
    struct coroutine_traits<task, int> {
        using promise_type = ::promise_type;
    };
}

task long_computation(int steps) {
    for (int i = 1; i <= steps; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        co_yield i;
    }
    co_return;
}

void print_progress(int current, int total) {
    const int bar_width = 48;
    const std::string name[] = {"М", "А", "К", "С"};
    const int name_size = 6;

    int pos = current * bar_width / total;
    float percent = static_cast<double>(current) / total * 100.0;
    std::string bar;

    for (int i = 0; i < bar_width; ++i) {
        if (i < pos)
            bar += name[i % name_size];
        else
            bar += ' ';
    }

    std::cout << "\r[" << bar << "] " << std::fixed << std::setprecision(1) << percent << "%" << std::flush;
}

int main() {
    constexpr int TOTAL_STEPS = 100;
    auto coro = long_computation(TOTAL_STEPS);

    print_progress(0, TOTAL_STEPS);

    while (!coro.done()) {
        coro.resume();

        if (!coro.done())
            print_progress(coro.get_value(), TOTAL_STEPS);
    }

    std::cout << "\nDONE" << std::endl;
    return 0;
}
