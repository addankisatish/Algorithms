#include <iostream>
#include <thread>
#include <stdexcept>

class joining_thread {
public:
    // Construct from any callable, just like std::thread
    template <typename Callable, typename... Args>
    explicit joining_thread(Callable&& f, Args&&... args)
        : t_(std::forward<Callable>(f), std::forward<Args>(args)...) {}

    // Destructor joins if still joinable, so we never terminate
    ~joining_thread() {
        if (t_.joinable()) {
            t_.join();
        }
    }

    // Threads are movable but not copyable, so we follow the same rule
    joining_thread(joining_thread&&) noexcept = default;
    joining_thread& operator=(joining_thread&& other) noexcept {
        if (this != &other) {
            if (t_.joinable()) {
                t_.join();
            }
            t_ = std::move(other.t_);
        }
        return *this;
    }
    joining_thread(const joining_thread&) = delete;
    joining_thread& operator=(const joining_thread&) = delete;

    std::thread& get() { return t_; }

private:
    std::thread t_;
};

void runInventorySync() {
    std::cout << "Inventory sync ran to completion" << std::endl;
}

int processOrders(bool invalidInput) {
    joining_thread syncJob(runInventorySync);

    if (invalidInput) {
        throw std::runtime_error("bad input");
    }
    return 0;
}

int main() {
    try {
        processOrders(true);
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << std::endl;
    }
    return 0;
}