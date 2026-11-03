#include <iostream>
#include <thread>

int main() {
    std::thread t([] {});
    std::cout << std::boolalpha
              << (t.get_id() == std::thread::id{}) << "\n";
    t.join();
    std::cout << (t.get_id() == std::thread::id{}) << "\n";
    return 0;
}

// output: false, true
// Explanation: A joinable std::thread has a real thread id, 
// so before join() its id is not the default std::thread::id{}. 
// After join(), the std::thread object no longer represents a thread of execution, 
// so get_id() returns the default id.