#include <iostream>
#include <vector>
using namespace std;


// Definition for a Linked List node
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

// Default constructor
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

ListNode* Merge2Lists(ListNode* head1, ListNode* head2){
    ListNode *dummy = new ListNode(0);
    ListNode *prev = new ListNode(0);
    prev = dummy;
    
    while((head1 != NULL) && (head2 != NULL)) {
        if(head1->val <=  head2->val) {
            prev->next = head1;
            head1 = head1->next;
        } else {
            prev->next = head2;
            head2 = head2->next;
        }
        prev = prev->next;
    }
    if(head1){
        prev->next=head1;
    } else {
        prev->next = head2;
    }
    return dummy->next;
}

ListNode* MergeKLists(std::vector<ListNode*> lists){
    if (lists.size() > 0){
        int step = 1;
        while (step < lists.size()){
            for (int i=0; i<lists.size() - step ; i = i+(step *2)){
                lists[i] = Merge2Lists(lists[i], lists[i + step]);
            }
            step *= 2;
        }
        return lists[0];
    }
    return nullptr;
}

// What's happening conceptually: it's like a tournament bracket, 
// but in place on the array using strides instead of recursion:

// Round 1 (step=1): merge neighbors 1 apart → (0,1), (2,3).
// Round 2 (step=2): merge results 2 apart → (0,2) — this combines the two pairs from round 1.
// Round 3 (step=4): merge results 4 apart → (0,4).

// Summary of what the code does for n=5:

// step=1: merges (0,1) and (2,3) — pairs up adjacent lists. 
//    Index 4 is left alone (no partner at this stride).

// step=2: merges (0,2) — combines the two merged pairs from round 1 into one 4-list merge 
// sitting at index 0. Index 4 is still untouched.

// step=4: merges (0,4) — finally folds the leftover list at index 4 into the accumulated result.
// step=8: 8 < 5 is false, loop exits.

int main() {
	std::vector<std::vector<std::vector<int>>> inputLists = {{{21, 23, 42}, {1, 2, 4}},
        {{11, 41, 51}, {21, 23, 42}},
        {{2}, {1, 2, 4}, {25, 56, 66, 72}},
        {{11, 41, 51}, {2}, {2}, {2}, {1, 2, 4}},
        {{10, 30}, {15, 25}, {1, 7}, {3, 9}, {100, 300}, {115, 125}, {10, 70}, {30, 90}}
    };
	int k =1;
	for(int i = 0; i< inputLists.size(); i++ ){
		std::cout<<k<<".      Inputs lists:"<<std::endl;
		std::vector<ListNode*> ll_lists = {} ; 
		for(int j = 0; j< inputLists[i].size(); j++ ){
		    LinkedList* obj = new LinkedList();
			obj->createLinkedList(inputLists[i][j]);
			ll_lists.push_back(obj->head);
            std::cout<<"\t";
			display(ll_lists[j]);
		}
		k = k+1;
		std::cout<<"\n\tMerged list:\t"<<std::endl;
        std::cout<<"\t";
		display(MergeKLists(ll_lists));
		std::cout << std::string(100, '-') << "\n";
	}
	return 0;
}
