#include <iostream>
#include <thread>

void sendOrderConfirmation(int orderId) {
    std::cout << "Email sent for order #" << orderId << std::endl;
}

int main() {
    std::thread emailer(sendOrderConfirmation, 1042);
    emailer.join();
    return 0;
}