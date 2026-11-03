#include <vector>
#include <queue>
#include <iostream>

class EduTreeNode {
public:
    int data;
    EduTreeNode* left;
    EduTreeNode* right;
    EduTreeNode* parent;

    EduTreeNode(int value) : data(value), left(nullptr), right(nullptr), parent(nullptr) {}
};

class EduBinaryTree {
private:
    EduTreeNode* root;

    EduTreeNode* createBinaryTree(const std::vector<int>& nodes) {
        if (nodes.empty() || nodes[0] == 0) {
            return nullptr;
        }
        EduTreeNode* root = new EduTreeNode(nodes[0]);
        std::queue<EduTreeNode*> q;
        q.push(root);
        int i = 1;
        while (i < nodes.size()) {
            EduTreeNode* curr = q.front();
            q.pop();
            if (i < nodes.size() && nodes[i] != 0) {
                curr->left = new EduTreeNode(nodes[i]);
                curr->left->parent = curr;
                q.push(curr->left);
            }
            i++;
            if (i < nodes.size() && nodes[i] != 0) {
                curr->right = new EduTreeNode(nodes[i]);
                curr->right->parent = curr;
                q.push(curr->right);
            }
            i++;
        }
        return root;
    }

public:
    EduBinaryTree(const std::vector<int>& nodes) : root(createBinaryTree(nodes)) {}

    EduTreeNode* find(EduTreeNode* root, int value) {
        if (!root) {
            return nullptr;
        }
        std::queue<EduTreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            EduTreeNode* currentNode = q.front();
            q.pop();
            if (currentNode->data == value) {
                return currentNode;
            }
            if (currentNode->left) {
                q.push(currentNode->left);
            }
            if (currentNode->right) {
                q.push(currentNode->right);
            }
        }
        return nullptr;
    }

    EduTreeNode* getRoot() const {
        return root;
    }
};

EduTreeNode* LowestCommonAncestor(EduTreeNode* p, EduTreeNode* q) {
  
    // Initialize two pointers
    EduTreeNode* ptr1 = p;
    EduTreeNode* ptr2 = q;
    
    // Traverse until they meet
    while (ptr1 != ptr2) {
        
        // Move ptr1 to parent node or switch to the other node if reached the root
        if (ptr1->parent != nullptr) {
            ptr1 = ptr1->parent;
        } else {
            ptr1 = q;
        }
        
        // Move ptr2 to parent node or switch to the other node if reached the root
        if (ptr2->parent != nullptr) {
            ptr2 = ptr2->parent;
        } else {
            ptr2 = p;
        }
    }
    
    // Return ptr1 or ptr2, since they are the same at this point
    return ptr1;
}

// Driver code
int main() {
    std::vector<std::vector<int>> input_trees = {
        {100, 50, 200, 25, 75, 350},
        {100, 200, 75, 50, 25, 350},
        {350, 100, 75, 50, 200, 25},
        {100, 50, 200, 25, 75, 350},
        {25, 50, 75, 100, 200, 350}
    };
    std::vector<std::vector<int>> input_nodes = {
        {25, 75},
        {50, 350},
        {100, 200},
        {50, 25},
        {350, 200}
    };

    for (int i = 0; i < input_trees.size(); i++) {
        EduBinaryTree tree(input_trees[i]);
        std::cout << (i + 1) << ".\tBinary tree:" << std::endl;
        //display_tree(tree.getRoot());
        //std::cout << "\n\tp = " << input_nodes[i][0] << std::endl;
        //std::cout << "\tq = " << input_nodes[i][1] << std::endl;

        EduTreeNode* p = tree.find(tree.getRoot(), input_nodes[i][0]);
        EduTreeNode* q = tree.find(tree.getRoot(), input_nodes[i][1]);

        EduTreeNode* lca = LowestCommonAncestor(p, q);
        std::cout << "\n\tLowest common ancestor: " << lca->data << std::endl;
        std::cout << std::string(100, '-') << std::endl;
    }

    return 0;
}