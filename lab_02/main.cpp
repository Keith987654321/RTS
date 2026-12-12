#include <chrono>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

std::mutex m;

void Func(std::string name)
{
    long double i = 0;

    auto end = std::chrono::steady_clock::now() + std::chrono::seconds(1);

    while (std::chrono::steady_clock::now() < end) {
        i += 0.000000001L;
    }

    m.lock();
    std::cout << name << ": " << i << std::endl;
    m.unlock();
}

int main()
{
    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    std::thread thread3(Func, "t3");
    thread1.join();
    thread2.join();
    thread3.join();

    std::system("pause");
}
