#include <iostream>
#include <thread>
using namespace std;


void runTask(const std::string& taskName) {
    std::cout << taskName << " running on thread "
              << std::this_thread::get_id() << std::endl;
}

int main() {
    std::cout << "Main thread is " << std::this_thread::get_id() << std::endl;

    std::thread t1(runTask, "Inventory refresh");
    std::thread t2(runTask, "Send confirmation");

    std::cout << "t1 id: " << t1.get_id() << std::endl;
    std::cout << "t2 id: " << t2.get_id() << std::endl;

    t1.join();
    t2.join();
    return 0;
}