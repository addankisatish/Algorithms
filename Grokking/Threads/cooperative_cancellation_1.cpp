// There is also an automatic request_stop() baked into the destructor itself. 
// When a std::jthread is destroyed while the worker is still running, 
// the destructor first calls request_stop() and then join(). 
// So a long-running cancellable loop whose owning scope exits has its destructor signal 
// the worker to stop and wait for it, all in one step. 
// That is a meaningful difference from std::thread, 
// which would just block on join() and hope the work finishes.

#include <iostream>
#include <thread>
#include <chrono>

void backgroundLoop(std::stop_token stoken) {
    int tick = 0;
    while (!stoken.stop_requested()) {
        std::cout << "tick " << tick++ << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(40));
    }
    std::cout << "Loop exiting after " << tick << " ticks" << std::endl;
}

int main() {
    {
        std::jthread loop(backgroundLoop);
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
        // scope ends here; jthread destructor requests stop and joins
    }
    std::cout << "Main: scope ended" << std::endl;
    return 0;
}

// tick 0
// tick 1
// tick 2
// tick 3
// Loop exiting after 4 ticks
// Main: scope ended