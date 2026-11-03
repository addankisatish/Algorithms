#include <iostream>
#include <vector>
using namespace std;

class ListNode {
 public:
    int val;
    ListNode* next;

    // Constructor
    ListNode(int val = 0, ListNode* next = nullptr);
};

ListNode* RemoveNthLastNode(ListNode* head, int n) {
    // Create a dummy node to handle edge case of removing the head
    ListNode* dummy = new ListNode(0, head);
    
    // Initialize two pointers starting at the dummy node
    ListNode* fast = dummy;
    ListNode* slow = dummy;
    // Advance fast pointer n+1 steps ahead so the gap between fast and 
    // slow is n
    for (int i = 0; i < n + 1; i++) {
        fast = fast->next;
    }
    // Move both pointers until fast reaches the end
    while (fast != nullptr) {
        fast = fast->next;
        slow = slow->next;
    }
    // slow is now pointing to the node just before the target node
    ListNode* toDelete = slow->next;
    slow->next = slow->next->next;
    delete toDelete;
    // Return the head of the modified list (skip dummy)
    ListNode* result = dummy->next;
    delete dummy;
    return result;
}

int main() {
    
    std::vector<std::pair<std::vector<int>, int>> testCases = {
        {{10, 20, 30, 40, 50}, 1},       // Remove last node
        {{5, 10, 15}, 3},                 // Remove first node (head)
        {{7, 14, 21, 28}, 2},             // Remove 2nd from end
        {{0, 1, 2, 3, 4, 5, 6}, 4},      // Remove 4th from end
        {{99, 50}, 2},                    // Remove head in a 2-element list
    };
    // Iterate through each test case and print results
    for (int i = 0; i < (int)testCases.size(); i++) {
        auto& [values, n] = testCases[i];
        ListNode* head = buildList(values);
        ListNode* result = RemoveNthLastNode(head, n);
        std::vector<int> resultVec = toList(result);
        std::cout << i + 1 << ".\tInput array: [";
        for (int j = 0; j < (int)values.size(); j++) {
            if (j > 0) std::cout << ", ";
            std::cout << values[j];
        }
        std::cout << "]" << std::endl;
        std::cout << "\tTarget: " << n << std::endl;
        std::cout << "\tResult: [";
        for (int j = 0; j < (int)resultVec.size(); j++) {
            if (j > 0) std::cout << ", ";
            std::cout << resultVec[j];
        }
        std::cout << "]" << std::endl;
        std::cout << std::string(100, '-') << std::endl;
    }
    return 0;
}