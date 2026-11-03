/*****************************************
 * You are given the heads of two singly linked lists, headA and headB, to determine whether the two lists 
 * intersect. 
 * If they intersect, return the node where the intersection begins. Otherwise, return NULL.
 * 
 * The main idea of the algorithm is to equalize the traversal paths of both lists 
 * without calculating their lengths. 
 * 
 * The intersection of two linked lists occurs at a node that is identical in memory for both lists,
 *  meaning all subsequent nodes from that point onward are shared. 
 * Because both lists share the same tail segment but may differ in their prefix lengths, 
 * the optimal solution ensures both pointers travel an equal total distance. 
 * Traditionally, to align the two lists, we would set a pointer at the start of the shorter list 
 * (length N) ) and another at the first possible matching node of the longer list (length M), 
 * which lies M-N ahead.
 * 
 * However, instead of explicitly computing this offset, 
 * the optimal two-pointer approach achieves the same alignment implicitly. 
 * 
 * Each pointer starts at the head of one list, and when it reaches the end, 
 * it switches to the head of the other list. 
 * 
 * This ensures that both pointers travel the same total distance, 
 * specifically the length of listA + listB, so that they become aligned 
 * when they reach the intersection point, if one exists. 
 * If there is no intersection, both pointers eventually reach NULL at the same time.
 * 
 ****************************************************/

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

// Constructor implementation
ListNode::ListNode(int val, ListNode* next) {
    this->val = val;
    this->next = next;
}

class LinkedList {
public:
    ListNode* head;

    // Constructors
    LinkedList();
    LinkedList(const vector<int>& values);

    // Function to create a linked list from a vector of values
    void createLinkedList(const vector<int>& values);

    // Destructor
    ~LinkedList();
};

// Function to display the linked list
void display(ListNode* head);

LinkedList::LinkedList() {
    head = nullptr;
}

// Constructor to initialize from a vector of values
LinkedList::LinkedList(const vector<int>& values) {
    head = nullptr;
    createLinkedList(values);
}

// Function to create a linked list from a vector of values
void LinkedList::createLinkedList(const vector<int>& values) {
    if (values.empty()) {
        head = nullptr;
        return;
    }

    head = new ListNode(values[0]);
    ListNode* current = head;
    for (size_t i = 1; i < values.size(); i++) {
        current->next = new ListNode(values[i]);
        current = current->next;
    }
}

// Destructor to free memory
LinkedList::~LinkedList() {
    ListNode* current = head;
    while (current) {
        ListNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
}

// Function to display the linked list
void display(ListNode* head) {
    ListNode* current = head;
    while (current) {
        cout << current->val << " -> ";
        current = current->next;
    }
    cout << "None" << endl;
}

ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
    // Initialize two pointers for traversing the two linked lists
    ListNode* ptrA = headA;
    ListNode* ptrB = headB;

    // Traverse both lists until the two pointers meet
    // or both become null (meaning there’s no intersection)
    while (ptrA != ptrB) {
        // Move pointer A one step ahead.
        // If it reaches the end of its list, redirect it to the head of list B.
        ptrA = ptrA ? ptrA->next : headB;

        // Move pointer B one step ahead.
        // If it reaches the end of its list, redirect it to the head of list A.
        ptrB = ptrB ? ptrB->next : headA;
    }

    // Either both pointers meet at the intersection node
    // or both become null (no intersection).
    return ptrA;
}

// Driver code
int main() {
    vector<vector<int>> listA_values = {
        {4,1,8,4,5}, {1,2,3}, {1,2,3}, {2,6,4}, {1}, {2,3,6,21,5}
    };
    vector<vector<int>> listB_values = {
        {5,6,6,8,4,5}, {4,5,6}, {1,2,3}, {1,5,4}, {1}, {7,21,5}
    };
    vector<int> skipA = {2,3,0,2,0,3};
    vector<int> skipB = {3,3,0,2,0,1};
    vector<int> intersect_val = {8,0,1,4,1,21};

    LinkedList listA, listB;

    for (int i = 0; i < listA_values.size(); ++i) {
        listA.createLinkedList(listA_values[i]);
        listB.createLinkedList(listB_values[i]);

        if (skipA[i] == 0 && skipB[i] == 0) {
            listB.head = listA.head;
        } 
        else if (skipA[i] < listA_values[i].size() && skipB[i] < listB_values[i].size()) {
            ListNode* nodeA = listA.head;
            for (int j = 0; j < skipA[i]; ++j)
                nodeA = nodeA->next;

            ListNode* nodeB = listB.head;
            for (int j = 0; j < skipB[i] - 1; ++j)
                nodeB = nodeB->next;

            nodeB->next = nodeA;
        }

        ListNode* res = getIntersectionNode(listA.head, listB.head);

        cout << i+1 << ".\tList A: "; display(listA.head);
        cout << "\tList B: "; display(listB.head);
        cout << "\tskipA: " << skipA[i] << "\n";
        cout << "\tskipB: " << skipB[i] << "\n";
        cout << "\tintersect_val: " << intersect_val[i] << "\n";
        
        if (res) cout << "\n\tOutput: Intersected at " << res->val << "\n";
        else cout << "\n\tOutput: No intersection\n";
        
        cout << string(100, '-') << "\n";

        listA.head = nullptr;
        listB.head = nullptr;
    }
}