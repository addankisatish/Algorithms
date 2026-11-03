#include <iostream>
#include <unordered_map>
using namespace std;

class LRUCache {
private:
    struct Node {
        int key, value;
        Node* prev;
        Node* next;
        Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;
    unordered_map<int, Node*> cache; // key -> node

    // Dummy head/tail sentinels simplify edge cases (empty list, single node)
    Node* head; // head->next = most recently used
    Node* tail; // tail->prev = least recently used

    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insertAtFront(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

    void moveToFront(Node* node) {
        removeNode(node);
        insertAtFront(node);
    }

public:
    LRUCache(int cap) : capacity(cap) {
        head = new Node(-1, -1);
        tail = new Node(-1, -1);
        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        if (cache.find(key) == cache.end()) {
            return -1; // not found
        }
        Node* node = cache[key];
        moveToFront(node);
        return node->value;
    }

    void put(int key, int value) {
        if (cache.find(key) != cache.end()) {
            // Key exists -- update value and move to front
            Node* node = cache[key];
            node->value = value;
            moveToFront(node);
            return;
        }

        // New key
        if ((int)cache.size() >= capacity) {
            // Evict least recently used (node just before tail)
            Node* lru = tail->prev;
            removeNode(lru);
            cache.erase(lru->key);
            delete lru;
        }

        Node* newNode = new Node(key, value);
        insertAtFront(newNode);
        cache[key] = newNode;
    }

    ~LRUCache() {
        Node* curr = head;
        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
    }
};

int main() {
    LRUCache lru(2); // capacity 2

    lru.put(1, 1);
    lru.put(2, 2);
    cout << lru.get(1) << endl;   // 1 (found, and 1 becomes most recently used)

    lru.put(3, 3);                // evicts key 2 (least recently used)
    cout << lru.get(2) << endl;   // -1 (evicted)

    lru.put(4, 4);                // evicts key 1 (least recently used)
    cout << lru.get(1) << endl;   // -1 (evicted)
    cout << lru.get(3) << endl;   // 3
    cout << lru.get(4) << endl;   // 4

    return 0;
}