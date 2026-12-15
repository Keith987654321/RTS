#include <chrono>
#include <functional>
#include <iostream>
#include <mutex>
#include <thread>

const int maxEaten = 10000;

int dish1, dish2, dish3;
int eaten1, eaten2, eaten3;
bool ate1, ate2, ate3;

bool cooked;
int finished;
int result;

std::mutex m;

void Fatso(int& dish, int& eaten, bool& ate, int gluttony) {
    while (true) {
        m.lock();

        if (result != 0) {
            m.unlock();
            return;
        }

        if (!cooked || ate) {
            m.unlock();
            std::this_thread::yield();
            continue;
        }

        if (dish <= gluttony) {
            eaten += dish;
            dish = 0;
            result = 1;
            m.unlock();
            return;
        }

        dish -= gluttony;
        eaten += gluttony;
        ate = true;
        ++finished;

        if (eaten > maxEaten) {
            m.unlock();
            return;
        }

        m.unlock();
        std::this_thread::yield();
    }
}

void Cook(int efficiency_factor) {
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);

    while (true) {
        m.lock();

        if (std::chrono::steady_clock::now() >= deadline) {
            result = 3;
            m.unlock();
            return;
        }

        int portions = 0;
        if (eaten1 <= maxEaten) {
            dish1 += efficiency_factor;
            ++portions;
        }
        if (eaten2 <= maxEaten) {
            dish2 += efficiency_factor;
            ++portions;
        }
        if (eaten3 <= maxEaten) {
            dish3 += efficiency_factor;
            ++portions;
        }

        cooked = true;
        m.unlock();

        while (true) {
            m.lock();

            if (result != 0) {
                m.unlock();
                return;
            }

            if (finished == portions) {
                if (eaten1 > maxEaten && eaten2 > maxEaten && eaten3 > maxEaten) {
                    result = 2;
                    m.unlock();
                    return;
                }

                cooked = false;
                finished = 0;
                ate1 = ate2 = ate3 = false;

                m.unlock();
                break;
            }

            if (std::chrono::steady_clock::now() >= deadline) {
                result = 3;
                m.unlock();
                return;
            }

            m.unlock();
            std::this_thread::yield();
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void Run(int gluttony, int efficiency_factor) {
    dish1 = dish2 = dish3 = 3000;
    eaten1 = eaten2 = eaten3 = 0;
    ate1 = ate2 = ate3 = false;
    cooked = false;
    finished = 0;
    result = 0;

    std::cout << "gluttony = " << gluttony << std::endl;
    std::cout << "efficiency_factor = " << efficiency_factor << std::endl;

    std::thread fatso1(Fatso, std::ref(dish1), std::ref(eaten1), std::ref(ate1), gluttony);
    std::thread fatso2(Fatso, std::ref(dish2), std::ref(eaten2), std::ref(ate2), gluttony);
    std::thread fatso3(Fatso, std::ref(dish3), std::ref(eaten3), std::ref(ate3), gluttony);
    std::thread cook(Cook, efficiency_factor);

    cook.join();
    fatso1.join();
    fatso2.join();
    fatso3.join();

    if (result == 1) {
        std::cout << "Кука уволили" << std::endl;
    } else if (result == 2) {
        std::cout << "Кук не получил зарплату." << std::endl;
    } else if (result == 3) {
        std::cout << "Кук уволился сам" << std::endl;
    }

    std::cout << "Толстяк 1 съел " << eaten1 << ", осталось " << dish1 << std::endl;
    std::cout << "Толстяк 2 съел " << eaten2 << ", осталось " << dish2 << std::endl;
    std::cout << "Толстяк 3 съел " << eaten3 << ", осталось " << dish3 << "\n\n";
}

int main() {
    // Run(100, 1);
    // Run(3000, 3000);
    Run(1, 1);
}
