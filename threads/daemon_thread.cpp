// daemon_thread.cpp
#include <iostream>
#include <thread>
#include <chrono>

void backgroundTask() {
    for (int i = 1; i <= 5; ++i) {
        std::cout << "Background task running: step " << i << "\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    std::cout << "Background task done.\n";
}

int main() {
    std::thread bg(backgroundTask);
    bg.detach();  // detached = cannot join later, runs in background

    std::cout << "Main thread continues immediately.\n";
    std::this_thread::sleep_for(std::chrono::seconds(3));
    std::cout << "Main may end before background finishes (daemon-like).\n";
    return 0;
}
