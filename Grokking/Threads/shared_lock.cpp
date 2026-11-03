// std::mutex treats every access the same way: one thread at a time, full stop. 
// But many real workloads are read-heavy. A product catalog gets thousands of reads per write. 
// A configuration object is read on every request and updated once an hour. 
// Forcing all those reads to serialize is wasteful when none of them modify anything.

// std::shared_mutex, added in C++17 and declared in <shared_mutex>, provides two locking modes:

// Exclusive lock (lock(), unlock()): one writer, no readers, just like a regular mutex.
// Shared lock (lock_shared(), unlock_shared()): any number of readers, 
// but no writer can hold it at the same time.

#include <iostream>
#include <map>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>
#include <vector>

std::map<std::string, double> priceCatalog = {
    {"book", 12.99},
    {"mug", 7.50},
    {"shirt", 19.99}
};
std::shared_mutex catalogMutex;

double readPrice(const std::string& product) {
    std::shared_lock<std::shared_mutex> lock(catalogMutex);  // shared (reader)
    auto it = priceCatalog.find(product);
    return it != priceCatalog.end() ? it->second : -1.0;
}

void updatePrice(const std::string& product, double price) {
    std::unique_lock<std::shared_mutex> lock(catalogMutex);  // exclusive (writer)
    priceCatalog[product] = price;
}

int main() {
    std::vector<std::thread> readers;
    for (int i = 0; i < 5; ++i) {
        readers.emplace_back([] {
            std::cout << "book: $" << readPrice("book") << std::endl;
        });
    }

    std::thread writer([] {
        updatePrice("book", 14.99);
    });

    for (auto& t : readers) t.join();
    writer.join();

    std::cout << "Final book price: $" << readPrice("book") << std::endl;
    return 0;
}

// All five reader threads can hold catalogMutex simultaneously when no writer is active. 
// The writer waits until the current readers finish, then takes exclusive access, 
// blocking any new readers until it's done.

// std::shared_mutex is more expensive than std::mutex per operation, 
// because the implementation has to track reader counts and coordinate between readers and writers. 
// The benefit comes from parallelism: many readers progressing at once. 
// So it pays off only when reads dominate writes and the critical sections are long 
// enough that parallelism matters.

// std::shared_mutex is slower per lock than std::mutex. 
// It pays off only when reads dominate (think 10:1 or more) and the critical section 
// does enough work that running readers in parallel is worth the extra overhead. 
// For tiny critical sections with mixed reads and writes, a plain std::mutex is usually faster.

// There's also a writer-starvation risk to be aware of. 
// If readers keep arriving while a writer waits, some implementations let the readers in indefinitely, 
// and the writer never gets a turn. 
// Most implementations have logic to prevent this, but the standard doesn't guarantee fairness. 
// For a steady stream of readers and rare writers, monitor write latency in production.