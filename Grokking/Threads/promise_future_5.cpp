#include <iostream>
#include <future>
#include <thread>

int main() {
    std::future<int> orphan;
    {
        std::promise<int> p;
        orphan = p.get_future();
        // p goes out of scope here without setting anything
    }

    try {
        int v = orphan.get();
        std::cout << v << std::endl;
    } catch (const std::future_error& e) {
        std::cout << "Future error: " << e.what() << std::endl;
    }
    return 0;
}