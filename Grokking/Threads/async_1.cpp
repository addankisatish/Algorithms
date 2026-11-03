#include <iostream>
#include <future>
#include <vector>
#include <string>
#include <thread>
#include <chrono>

struct Quote {
    std::string carrier;
    double price;
};

Quote fetchQuote(std::string carrier) {
    // Each carrier responds after 100-300ms in real life.
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    double price = 0.0;
    if (carrier == "FedEx") price = 8.99;
    else if (carrier == "UPS") price = 7.49;
    else if (carrier == "USPS") price = 5.20;
    else price = 12.00;
    return {std::move(carrier), price};
}

int main() {
    std::vector<std::string> carriers = {"FedEx", "UPS", "USPS", "DHL"};
    std::vector<std::future<Quote>> futures;

    auto start = std::chrono::steady_clock::now();

    for (const auto& c : carriers) {
        futures.push_back(std::async(std::launch::async, fetchQuote, c));
    }

    // Now collect them.
    Quote cheapest{"none", 1e9};
    for (auto& f : futures) {
        Quote q = f.get();
        std::cout << q.carrier << ": $" << q.price << std::endl;
        if (q.price < cheapest.price) cheapest = q;
    }

    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - start).count();

    std::cout << "Cheapest: " << cheapest.carrier << " at $" << cheapest.price << std::endl;
    std::cout << "Total time: " << elapsed << "ms" << std::endl;
    return 0;
}