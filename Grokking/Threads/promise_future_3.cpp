// valid(): Is There a Shared State?
// A future is valid if it's associated with a shared state. 
// Default-constructed futures are not valid. 
// A future that has had get() called on it is no longer valid. valid() allows a check before acting.

#include <iostream>
#include <future>

int main() {
    std::future<int> empty;
    std::cout << "Empty future valid? " << std::boolalpha << empty.valid() << std::endl;

    std::promise<int> p;
    std::future<int> filled = p.get_future();
    std::cout << "Filled future valid? " << filled.valid() << std::endl;

    p.set_value(7);
    int v = filled.get();
    std::cout << "After get, valid? " << filled.valid() << std::endl;
    std::cout << "Value was: " << v << std::endl;

    return 0;
}