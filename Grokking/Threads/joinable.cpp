#include <iostream>
#include <thread>

void sendEmail(int orderId) {
    std::cout << "Sending confirmation for order " << orderId << std::endl;
}

int main() {
    std::thread empty;
    std::cout << "empty.joinable() = " << empty.joinable() << std::endl;

    std::thread worker(sendEmail, 1001);
    std::cout << "worker.joinable() = " << worker.joinable() << std::endl;

    worker.join();
    std::cout << "after join, worker.joinable() = " << worker.joinable() << std::endl;

    return 0;
}

// The default-constructed std::thread is not joinable because it never had a thread to begin with. 
// The one built from sendEmail is joinable until join() returns, then flips back to not-joinable. 
// Both states are valid; the failure mode is destroying the object while the flag is still on.

// join() is a blocking call. It waits for the thread's callable to return, 
// and only then does the function on the calling thread continue. 
// It synchronizes with the background work before moving on.

// After join() returns, the std::thread object is no longer joinable. 
// Calling join() again on the same object throws std::system_error.

