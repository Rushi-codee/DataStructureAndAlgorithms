# Assignment 31: Binary Search Tree (BST) Operations  

---

## Title  
Program to perform Binary Search Tree (BST) operations — Create, Insert, Delete, and Level-wise Display

---

## Aim  
To design and implement a C++ program that performs Binary Search Tree (BST) operations, including creation, insertion, deletion, and level-wise display of elements.

---

## Theory  

A **Binary Search Tree (BST)** is a hierarchical data structure in which each node has at most two children — a **left child** and a **right child**.  
It follows the **BST property**:  
- All nodes in the left subtree have values **less than** the parent node.  
- All nodes in the right subtree have values **greater than** the parent node.  

**Operations:**  
1. **Create:** Initialize an empty BST.  
2. **Insert:** Add each element at its proper position following the BST rule.  
3. **Delete:** Remove a node while maintaining BST structure.  
   - Case 1: Node is a leaf → remove it directly.  
   - Case 2: Node has one child → replace it with its child.  
   - Case 3: Node has two children → replace it with its inorder successor.  
4. **Level-wise Display:** Print all nodes level by level using a queue.  

---

## Algorithm  

1. Start the program.  
2. Define a `Node` class with `data`, `left`, and `right` members.  
3. Create a `BST` class with the following functions:  
   - `insertNode()` — insert a new node.  
   - `deleteNode()` — delete a node maintaining BST property.  
   - `findMin()` — find the smallest node in the right subtree.  
   - `levelOrder()` — display the tree level-wise.  
4. In `main()`, provide a menu-driven interface for performing the operations.  
5. Stop the program.  

---

## Code  

```cpp
#include <iostream>
#include <queue>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};

class BST {
public:
    Node* root;

    BST() {
        root = NULL;
    }

    Node* insertNode_rsp(Node* root_rsp, int val_rsp) {
        if (root_rsp == NULL)
            return new Node(val_rsp);

        if (val_rsp < root_rsp->data)
            root_rsp->left = insertNode_rsp(root_rsp->left, val_rsp);
        else if (val_rsp > root_rsp->data)
            root_rsp->right = insertNode_rsp(root_rsp->right, val_rsp);

        return root_rsp;
    }

    Node* findMin_rsp(Node* node_rsp) {
        while (node_rsp && node_rsp->left != NULL)
            node_rsp = node_rsp->left;
        return node_rsp;
    }

    Node* deleteNode_rsp(Node* root_rsp, int val_rsp) {
        if (root_rsp == NULL)
            return root_rsp;

        if (val_rsp < root_rsp->data)
            root_rsp->left = deleteNode_rsp(root_rsp->left, val_rsp);
        else if (val_rsp > root_rsp->data)
            root_rsp->right = deleteNode_rsp(root_rsp->right, val_rsp);
        else {
            if (root_rsp->left == NULL) {
                Node* temp_rsp = root_rsp->right;
                delete root_rsp;
                return temp_rsp;
            } else if (root_rsp->right == NULL) {
                Node* temp_rsp = root_rsp->left;
                delete root_rsp;
                return temp_rsp;
            }

            Node* temp_rsp = findMin_rsp(root_rsp->right);
            root_rsp->data = temp_rsp->data;
            root_rsp->right = deleteNode_rsp(root_rsp->right, temp_rsp->data);
        }
        return root_rsp;
    }

    void levelOrder_rsp(Node* root_rsp) {
        if (root_rsp == NULL) {
            cout << "Tree is empty!" << endl;
            return;
        }

        queue<Node*> q_rsp;
        q_rsp.push(root_rsp);

        cout << "Level-wise display: ";
        while (!q_rsp.empty()) {
            Node* current_rsp = q_rsp.front();
            q_rsp.pop();

            cout << current_rsp->data << " ";

            if (current_rsp->left)
                q_rsp.push(current_rsp->left);
            if (current_rsp->right)
                q_rsp.push(current_rsp->right);
        }
        cout << endl;
    }
};

int main() {
    BST bst_rsp;
    int choice_rsp, value_rsp;

    while (true) {
        cout << "\n--- Binary Search Tree Menu ---" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Level-wise Display" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice_rsp;

        switch (choice_rsp) {
        case 1:
            cout << "Enter value to insert: ";
            cin >> value_rsp;
            bst_rsp.root = bst_rsp.insertNode_rsp(bst_rsp.root, value_rsp);
            cout << "Node inserted successfully." << endl;
            break;
        case 2:
            cout << "Enter value to delete: ";
            cin >> value_rsp;
            bst_rsp.root = bst_rsp.deleteNode_rsp(bst_rsp.root, value_rsp);
            cout << "Node deleted successfully." << endl;
            break;
        case 3:
            bst_rsp.levelOrder_rsp(bst_rsp.root);
            break;
        case 4:
            cout << "Exiting program." << endl;
            return 0;
        default:
            cout << "Invalid choice! Try again." << endl;
        }
    }
    return 0;
}
```
# Sample Output  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Delete Node  
3. Level-wise Display  
4. Exit  
Enter your choice: 1  
Enter value to insert: 10  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Delete Node  
3. Level-wise Display  
4. Exit  
Enter your choice: 1  
Enter value to insert: 20  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Delete Node  
3. Level-wise Display  
4. Exit  
Enter your choice: 1  
Enter value to insert: 30  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Delete Node  
3. Level-wise Display  
4. Exit  
Enter your choice: 1  
Enter value to insert: 40  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Delete Node  
3. Level-wise Display  
4. Exit  
Enter your choice: 3  
Level-wise display: 10 20 30 40  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Delete Node  
3. Level-wise Display  
4. Exit  
Enter your choice: 2  
Enter value to delete: 30  
Node deleted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Delete Node  
3. Level-wise Display  
4. Exit  
Enter your choice: 3  
Level-wise display: 10 20 40  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Delete Node  
3. Level-wise Display  
4. Exit  
Enter your choice: 4  
Exiting program.  

## Observation

The Binary Search Tree program successfully performs creation, insertion, deletion, and level-wise traversal operations while maintaining the BST property. It efficiently manages hierarchical data using recursion and dynamic memory allocation, with level-order traversal clearly representing the structure of the tree. The deletion logic correctly handles all cases of node removal, demonstrating how BSTs ensure efficient searching and organization of data in C++.