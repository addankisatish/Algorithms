// wait_for() and wait_until(): Timed Waits

// Sometimes blocking forever isn't acceptable. 
// wait_for(duration) waits up to the given duration; 
// wait_until(time_point) waits until a specific clock time. 

// Both return a std::future_status enum indicating why they returned.

#include <iostream>
#include <future>
#include <thread>
#include <chrono>

int main() {
    std::promise<std::string> customerDetails;
    std::future<std::string> detailsFuture = customerDetails.get_future();

    std::thread slowService([p = std::move(customerDetails)]() mutable {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        p.set_value("Alice, alice@example.com");
    });

    auto status = detailsFuture.wait_for(std::chrono::milliseconds(100));

    if (status == std::future_status::ready) {
        std::cout << "Got details: " << detailsFuture.get() << std::endl;
    } else if (status == std::future_status::timeout) {
        std::cout << "Customer service slow, falling back" << std::endl;
        std::cout << "Final value: " << detailsFuture.get() << std::endl;
    }

    slowService.join();
    return 0;
}




