// If the producer can't compute a value 
// (the payment gateway returned an error, the customer service is unreachable, the discount code is invalid), 
// it stores an exception instead. The consumer's get() rethrows that exception.

#include <iostream>
#include <future>
#include <thread>
#include <stdexcept>

void chargePayment(std::promise<std::string> result, double amount) {
    if (amount > 5000.0) {
        try {
            throw std::runtime_error("Payment declined: amount exceeds limit");
        } catch (...) {
            result.set_exception(std::current_exception());
            return;
        }
    }
    result.set_value("AUTH-XYZ-12345");
}

int main() {
    std::promise<std::string> authPromise;
    std::future<std::string> authFuture = authPromise.get_future();

    std::thread gateway(chargePayment, std::move(authPromise), 9999.99);

    try {
        std::string code = authFuture.get();
        std::cout << "Authorization: " << code << std::endl;
    } catch (const std::runtime_error& e) {
        std::cout << "Payment failed: " << e.what() << std::endl;
    }

    gateway.join();
    return 0;
}