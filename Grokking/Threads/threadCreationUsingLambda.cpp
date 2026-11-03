#include <iostream>
#include <thread>
#include <string>

int main() {
    std::string customer = "Priya";
    std::thread greeter([customer]() {
        std::cout << "Welcome back, " << customer << std::endl;
    });
    greeter.join();
    return 0;
}