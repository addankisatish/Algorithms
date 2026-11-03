#include <iostream>
#include <thread>
#include <vector>

void worker(int id) {
    std::cout << "Worker " << id << " on " << std::this_thread::get_id() << std::endl;
}

int main() {
    unsigned int n = std::thread::hardware_concurrency();
    if (n == 0) n = 4;   // fallback when the runtime won't say

    std::vector<std::thread> pool;
    pool.reserve(n);
    for (unsigned int i = 0; i < n; ++i) {
        pool.emplace_back(worker, i);
    }
    for (auto& t : pool) {
        t.join();
    }
    return 0;
}