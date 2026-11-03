#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

std::atomic<int> liveShoppers{0};
std::atomic<long> pageViews{0};

void browseSession() {
    liveShoppers.fetch_add(1);
    for (int i = 0; i < 5; i++) {
        pageViews++;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    liveShoppers.fetch_sub(1);
}

int main() {
    std::vector<std::thread> sessions;
    for (int i = 0; i < 20; i++) {
        sessions.emplace_back(browseSession);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    std::cout << "Mid-traffic live shoppers: " << liveShoppers.load() << std::endl;

    for (auto& t : sessions) {
        t.join();
    }

    std::cout << "Final live shoppers: " << liveShoppers.load() << std::endl;
    std::cout << "Total page views: " << pageViews.load() << std::endl;
    return 0;
}