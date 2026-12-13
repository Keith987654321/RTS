
#include <iostream>
#include <thread>
#include <mutex>
#include <string>

int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;
int dead_coins = 0;

std::mutex mtx;

void coin_sharing(std::string name, int& thief_coins, int& companion_coins) {
    while (true)
    {
        mtx.lock();

        if (coins <= dead_coins) {
            mtx.unlock();
            break;
        }

        if (thief_coins <= companion_coins) {
            coins--;
            thief_coins++;

            std::cout << name << " взял монету (Боб: " << Bob_coins << ", Том: " << Tom_coins
                << ", Осталось: " << coins << ")" << std::endl;
        }

        mtx.unlock();
    }
}

void run(int count) {
    coins = count;
    Bob_coins = 0;
    Tom_coins = 0;
    dead_coins = count % 2;

    std::cout << "\nНачальное количество монет: "
              << count << std::endl;

    std::thread thread1(coin_sharing, "Боб", std::ref(Bob_coins), std::ref(Tom_coins));

    std::thread thread2(coin_sharing, "Том", std::ref(Tom_coins), std::ref(Bob_coins));

    thread1.join();
    thread2.join();

    std::cout << "ИТОГ: Боб = " << Bob_coins << ", Том = " << Tom_coins
              << ", Покойник = " << dead_coins << ", Всего = "
              << Bob_coins + Tom_coins + dead_coins << std::endl;
}

int main()
{
    // run(0);
    // run(1);
    // run(2);
    // run(5);
    // run(100);
    run(101);

    return 0;
}
