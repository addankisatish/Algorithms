#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct ListNode {
      int val;
      ListNode *next;
      ListNode() : val(0), next(nullptr) {}
      ListNode(int x) : val(x), next(nullptr) {}
      ListNode(int x, ListNode *next) : val(x), next(next) {}
};

struct Comapare {
    bool operator()(ListNode* a, ListNode* b) {
        return a->val > b->val;
    }
};

ListNode* mergeKLists(vector<ListNode*>& lists) {
    if(lists.empty()) {
        return nullptr;
    }

    // put all the nodes in the heap
    priority_queue<ListNode*, vector<ListNode *>, Comapare> minHeap;
    for(ListNode* node : lists) {
        if(node) {
            minHeap.push(node);
        }
    }

    ListNode dummy(0);
    ListNode *curr = &dummy;

    while(!minHeap.empty()) {
        // Get the top node
        ListNode *top = minHeap.top();
        minHeap.pop();

        curr->next = top;
        curr = curr->next;

        if(top->next) {
            minHeap.push(top->next);
        }
    }
    return dummy.next;
}

ListNode* buildList(vector<int> vals) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int x : vals) {
        tail->next = new ListNode(x);
        tail = tail->next;
    }
    return dummy.next;
}

// Print a linked list as [1,2,3]
void printList(ListNode* head) {
    cout << "[";
    while (head) {
        cout << head->val;
        if (head->next) cout << ",";
        head = head->next;
    }
    cout << "]" << endl;
}

int main() {
    vector<ListNode*> lists = {
        buildList({1, 4, 5}),
        buildList({1, 3, 4}),
        buildList({2, 6})
    };

    ListNode* merged = mergeKLists(lists);
    printList(merged); // 1 1 2 3 4 4 5 6

    return 0;
}