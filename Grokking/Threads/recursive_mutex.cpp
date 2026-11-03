// The same thread can lock it multiple times; 
// the mutex keeps a recursion count and is only fully released when the count drops to zero.

#include <mutex>
#include <vector>

class Order {
    std::recursive_mutex m;
    int total = 0;
public:
    void addItem(int price) {
        std::lock_guard<std::recursive_mutex> lock(m);
        total += price;
    }

    void addItems(const std::vector<int>& prices) {
        std::lock_guard<std::recursive_mutex> lock(m);  // first acquisition
        for (int p : prices) {
            addItem(p);  // works: recursive acquisition by same thread
        }
    }
};