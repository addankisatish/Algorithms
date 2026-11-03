#include <iostream>
#include <thread>
using namespace std;

void increment(int & x) {
    x++;
}

int main() {
    int x = 10;
    std::thread t(increment, std::ref(x));
    t.join();
    cout << x << endl;
    return 0;
}