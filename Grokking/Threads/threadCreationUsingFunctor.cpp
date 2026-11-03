#include <iostream>
#include <thread>

struct LogWriter {
    void operator()(const std::string& message) const {
        std::cout << "[log] " << message << std::endl;
    }
};

int main() {
    LogWriter writer;
    std::thread t(writer, "order placed");
    t.join();
    return 0;
}