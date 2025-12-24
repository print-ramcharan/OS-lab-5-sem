// thread_wait_condition.cpp
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

std::mutex mtx;
std::condition_variable cv;
bool ready = false;

void worker() {
    std::unique_lock<std::mutex> lock(mtx);
    std::cout << "Worker: waiting for signal...\n";

    cv.wait(lock, [] { return ready; }); // wait until ready == true

    std::cout << "Worker: received signal, continuing work.\n";
}

int main() {
    std::thread t(worker);

    std::this_thread::sleep_for(std::chrono::seconds(2));

    {
        std::lock_guard<std::mutex> lock(mtx);
        ready = true;
        std::cout << "Main: setting ready = true and notifying.\n";
    }
    cv.notify_one();  // wake worker

    t.join();
    std::cout << "Main: worker finished.\n";
    return 0;
}
