#include <iostream>
#include <thread>
#include <functional>

void addToCart(int& count) {
    count += 1;
}

int main() {
    int items = 0;
    std::thread t(addToCart, std::ref(items));
    t.join();
    std::cout << "Items in cart: " << items << std::endl;
    return 0;
}