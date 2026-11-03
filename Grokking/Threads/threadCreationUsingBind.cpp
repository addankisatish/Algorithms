#include <iostream>
#include <thread>
#include <functional>

void sendReminder(int orderId, int daysOverdue) {
    std::cout << "Order #" << orderId
              << " is " << daysOverdue << " days overdue" << std::endl;
}

int main() {
    auto task = std::bind(sendReminder, 2048, 3);
    std::thread t(task);
    t.join();
    return 0;
}