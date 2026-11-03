#include <iostream>
#include <thread>
#include <vector>
#include <functional>
#include <stdexcept>
#include <utility>

using namespace std;

class ThreadGroup {
    vector<thread> workers;

public:
    void add(thread t) {
        workers.push_back(move(t));
    }

    int size() const {
        return static_cast<int>(workers.size());
    }

    ~ThreadGroup() {
        for (thread& worker : workers) {
            if (worker.joinable()) {
                worker.join();
            }
        }
    }
};

void writeSquare(vector<int>& results, int index, int value) {
    results[index] = value * value;
}

int main() {
    vector<int> results(3, 0);

    try {
        ThreadGroup group;

        group.add(thread(writeSquare, ref(results), 0, 2));
        group.add(thread(writeSquare, ref(results), 1, 3));
        group.add(thread(writeSquare, ref(results), 2, 4));

        cout << "Group size before throw: " << group.size() << endl;
        throw runtime_error("batch failed");
    } catch (const runtime_error& e) {
        cout << "Caught: " << e.what() << endl;
    }

    cout << "Results: " << results[0] << " " << results[1] << " " << results[2] << endl;
    return 0;
}
