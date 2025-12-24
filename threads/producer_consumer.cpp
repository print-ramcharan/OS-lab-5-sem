// producer_consumer.cpp
#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <chrono>

std::queue<int> buffer;
const unsigned int BUFFER_SIZE = 5;

std::mutex mtx;
std::condition_variable cv_full, cv_empty;

bool done = false;

void producer() {
    for (int i = 1; i <= 10; ++i) {
        std::unique_lock<std::mutex> lock(mtx);
        cv_full.wait(lock, [] { return buffer.size() < BUFFER_SIZE; });

        buffer.push(i);
        std::cout << "Produced: " << i << "\n";

        cv_empty.notify_one();
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    // tell consumer we are done
    std::lock_guard<std::mutex> lock(mtx);
    done = true;
    cv_empty.notify_one();
}

void consumer() {
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);
        cv_empty.wait(lock, [] { return !buffer.empty() || done; });

        if (buffer.empty() && done)
            break;

        int item = buffer.front();
        buffer.pop();
        std::cout << "Consumed: " << item << "\n";

        cv_full.notify_one();
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
}

int main() {
    std::thread prod(producer);
    std::thread cons(consumer);

    prod.join();
    cons.join();

    std::cout << "Producer and Consumer finished.\n";
    return 0;
}
