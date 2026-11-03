#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// Reverses a list and returns the new head
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;
    while (curr) {
        ListNode* nextTemp = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextTemp;
    }
    return prev;
}

// Finds the node just before the middle-second-half split point
// (using the "first middle" variant so odd-length lists split cleanly)
ListNode* findMiddle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast->next != nullptr && fast->next->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    cout << "The middle node is: " << slow->val << endl;
    return slow;
}

bool isPalindrome(ListNode* head) {
    if (!head || !head->next) return true; // 0 or 1 node is trivially a palindrome

    // Step 1: find middle
    ListNode* mid = findMiddle(head);

    // Step 2: reverse second half
    ListNode* secondHalfStart = mid->next;
    mid->next = nullptr;               // split the list into two halves
    ListNode* reversedSecondHalf = reverseList(secondHalfStart);

    // Step 3: compare both halves
    ListNode* p1 = head;
    ListNode* p2 = reversedSecondHalf;
    bool result = true;
    while (p2 != nullptr) {            // second half is same length or shorter
        if (p1->val != p2->val) {
            result = false;
            break;
        }
        p1 = p1->next;
        p2 = p2->next;
    }

    // Step 4 (optional): restore the original list
    mid->next = reverseList(reversedSecondHalf);

    return result;
}

// Helper to build a list from an array
ListNode* buildList(int arr[], int n) {
    if (n == 0) return nullptr;
    ListNode* head = new ListNode(arr[0]);
    ListNode* curr = head;
    for (int i = 1; i < n; i++) {
        curr->next = new ListNode(arr[i]);
        curr = curr->next;
    }
    return head;
}

void printList(ListNode* head) {
    while (head) {
        cout << head->val << " ";
        head = head->next;
    }
    cout << endl;
}

int main() {
    int arr1[] = {1, 2, 3, 2, 1};
    ListNode* list1 = buildList(arr1, 5);
    cout << "List: "; printList(list1);
    cout << "Is palindrome? " << (isPalindrome(list1) ? "Yes" : "No") << endl;
    cout << "After check, list is still: "; printList(list1);

    int arr2[] = {1, 2, 3, 4};
    ListNode* list2 = buildList(arr2, 4);
    cout << "\nList: "; printList(list2);
    cout << "Is palindrome? " << (isPalindrome(list2) ? "Yes" : "No") << endl;

    return 0;
}