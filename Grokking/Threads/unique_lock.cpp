// Deferred locking is useful for constructing the lock object early but locking later, 
// often when locking multiple mutexes:
#include<mutex>

std::mutex inventoryMutex;
std::mutex cartMutex;

void checkout() {
    std::unique_lock<std::mutex> invLock(inventoryMutex, std::defer_lock);
    std::unique_lock<std::mutex> cartLock(cartMutex, std::defer_lock);

    // both wrappers exist but neither mutex is locked yet
    // ... do some unlocked work ...

    invLock.lock();   // now lock when ready
    cartLock.lock();
}

// The deadlock-safe way to lock both at once uses std::lock or std::scoped_lock.

std::unique_lock<std::mutex> lock(stockMutex, std::try_to_lock);
if (lock.owns_lock()) {
    // got the mutex, do the work
    --stock;
} else {
    // someone else has it, fall back to a different code path
}

// Adopt-lock is for the case where the mutex has already been locked by hand 
// (or by some lower-level function) and RAII should take over the unlocking responsibility:

stockMutex.lock();  // locked manually
std::unique_lock<std::mutex> lock(stockMutex, std::adopt_lock);
// no extra lock call, but destructor will unlock

// Beyond the tags, unique_lock supports unlocking and re-locking as needed:
void processBatch(const std::vector<Order>& orders) {
    std::unique_lock<std::mutex> lock(stockMutex);
    for (const auto& order : orders) {
        applyOrder(order);

        // release the lock briefly so other threads can make progress
        lock.unlock();
        notifyExternalSystem(order);
        lock.lock();
    }
}