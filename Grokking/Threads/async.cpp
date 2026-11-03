#include <iostream>
#include <future>
#include <string>

double getShippingQuote(const std::string& carrier) {
    // Pretend this calls a slow carrier API.
    if (carrier == "FedEx") return 8.99;
    if (carrier == "UPS")   return 7.49;
    return 12.00;
}

int main() {
    std::future<double> quote = std::async(std::launch::async, getShippingQuote, "FedEx");

    // Do other work here while the quote is being fetched.
    std::cout << "Computing cart total..." << std::endl;

    double price = quote.get();
    std::cout << "FedEx quote: $" << price << std::endl;
    return 0;
}