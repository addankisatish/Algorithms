#include <iostream>
#include <thread>
#include <memory>
#include <string>

struct Email {
    std::string subject;
    std::string body;
};

void send(std::unique_ptr<Email> email) {
    std::cout << "Sending: " << email->subject << std::endl;
}

int main() {
    auto email = std::make_unique<Email>(Email{"Order shipped", "Your order #1042..."});
    std::thread t(send, std::move(email));
    t.join();
    std::cout << "After join, email is " << (email ? "still held" : "moved away") << std::endl;
    return 0;
}