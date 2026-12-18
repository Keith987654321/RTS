#include <coroutine>
#include <iostream>
#include <exception>

struct promise;

struct coroutine : std::coroutine_handle<promise> {
    using promise_type = ::promise;
};

struct promise {
    coroutine get_return_object() {
        return {coroutine::from_promise(*this)};
    }

    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() { std::terminate(); }
};

int main() {
    coroutine h = [](int i) -> coroutine {
        std::cout << i << std::endl;
        co_return;
    }(2006);

    h.resume();
    h.destroy();

    return 0;
}
