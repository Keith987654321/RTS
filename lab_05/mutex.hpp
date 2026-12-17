#ifndef MUTEX_2_HPP
#define MUTEX_2_HPP

#include <atomic>
#include <cstdint>
#include <stdexcept>
#include <thread>

class Mutex {
private:
    enum : std::uint32_t {
        free = 0,
        held = 1,
        contended = 2
    };

    std::atomic<std::uint32_t> state{free};

public:
    void lock() {
        // Fast path: try to acquire the mutex immediately.
        if (try_lock()) {
            return;
        }

        // Spin before blocking.
        for (int i = 0; i < 200; ++i) {
            if (try_lock()) {
                return;
            }

            std::this_thread::yield();
        }

        // Slow path: mark contention and wait.
        while (true) {
            auto old = state.exchange(contended, std::memory_order_acquire);

            if (old == free) {
                return;
            }

            state.wait(contended, std::memory_order_relaxed);
        }
    }

    bool try_lock() {
        std::uint32_t expected = free;

        return state.compare_exchange_strong(
            expected, held,
            std::memory_order_acquire,
            std::memory_order_relaxed
        );
    }

    void unlock() {
        auto old = state.exchange(free, std::memory_order_release);

        switch (old) {
            case free:
                throw std::logic_error("already unlocked");

            case held:
                return;

            case contended:
                state.notify_one();
                return;
        }
    }
};

#endif
