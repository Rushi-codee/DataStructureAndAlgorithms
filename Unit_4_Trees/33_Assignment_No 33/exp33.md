# Assignment 33: Binary Search Tree (BST) Operations  

---

## Title  
Program to Create a Binary Search Tree (BST) and Find Minimum and Maximum Elements

---

## Aim  
To design and implement a C++ program that creates a Binary Search Tree (BST) and performs operations to find the minimum and maximum elements in the tree.

---

## Theory  

A Binary Search Tree (BST) is a hierarchical data structure where each node has at most two children.  
It satisfies the BST property:  
- The value of all nodes in the left subtree is less than the value of the root.  
- The value of all nodes in the right subtree is greater than the value of the root.  

**Operations:**  
1. **Create:** Initialize an empty BST.  
2. **Insert:** Add elements one by one maintaining the BST property.  
3. **Find Minimum:** Traverse to the **leftmost** node of the tree.  
4. **Find Maximum:** Traverse to the **rightmost** node of the tree.  

These operations demonstrate efficient searching and structural navigation using pointers and recursion.

---

## Algorithm  

1. Start the program.  
2. Define a `Node` class with `data`, `left`, and `right` members.  
3. Define a `BST` class that contains:  
   - `insertNode()` — to insert elements in the BST.  
   - `findMin()` — to find the node with the smallest value.  
   - `findMax()` — to find the node with the largest value.  
   - `inorder()` — to display elements of the BST in sorted order.  
4. In `main()`, provide a menu-driven interface for user interaction.  
5. Stop the program.  

---

## Code  

```cpp
#include <iostream>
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

    Node* findMin_rsp(Node* root_rsp) {
        if (root_rsp == NULL) return NULL;
        while (root_rsp->left != NULL)
            root_rsp = root_rsp->left;
        return root_rsp;
    }

    Node* findMax_rsp(Node* root_rsp) {
        if (root_rsp == NULL) return NULL;
        while (root_rsp->right != NULL)
            root_rsp = root_rsp->right;
        return root_rsp;
    }

    void inorder_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;
        inorder_rsp(root_rsp->left);
        cout << root_rsp->data << " ";
        inorder_rsp(root_rsp->right);
    }
};

int main() {
    BST bst_rsp;
    int choice_rsp, value_rsp;

    while (true) {
        cout << "\n--- Binary Search Tree Menu ---" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Display Inorder Traversal" << endl;
        cout << "3. Find Minimum Element" << endl;
        cout << "4. Find Maximum Element" << endl;
        cout << "5. Exit" << endl;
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
            cout << "Inorder Traversal: ";
            bst_rsp.inorder_rsp(bst_rsp.root);
            cout << endl;
            break;

        case 3: {
            Node* min_rsp = bst_rsp.findMin_rsp(bst_rsp.root);
            if (min_rsp)
                cout << "Minimum element in BST: " << min_rsp->data << endl;
            else
                cout << "Tree is empty!" << endl;
            break;
        }

        case 4: {
            Node* max_rsp = bst_rsp.findMax_rsp(bst_rsp.root);
            if (max_rsp)
                cout << "Maximum element in BST: " << max_rsp->data << endl;
            else
                cout << "Tree is empty!" << endl;
            break;
        }

        case 5:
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
2. Display Inorder Traversal  
3. Find Minimum Element  
4. Find Maximum Element  
5. Exit  
Enter your choice: 1  
Enter value to insert: 31  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Display Inorder Traversal  
3. Find Minimum Element  
4. Find Maximum Element  
5. Exit  
Enter your choice: 1  
Enter value to insert: 20  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Display Inorder Traversal  
3. Find Minimum Element  
4. Find Maximum Element  
5. Exit  
Enter your choice: 1  
Enter value to insert: 48  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Display Inorder Traversal  
3. Find Minimum Element  
4. Find Maximum Element  
5. Exit  
Enter your choice: 1  
Enter value to insert: 45  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Display Inorder Traversal  
3. Find Minimum Element  
4. Find Maximum Element  
5. Exit  
Enter your choice: 2  
Inorder Traversal: 20 31 45 48  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Display Inorder Traversal  
3. Find Minimum Element  
4. Find Maximum Element  
5. Exit  
Enter your choice: 3  
Minimum element in BST: 20  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Display Inorder Traversal  
3. Find Minimum Element  
4. Find Maximum Element  
5. Exit  
Enter your choice: 4  
Maximum element in BST: 48  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Display Inorder Traversal  
3. Find Minimum Element  
4. Find Maximum Element  
5. Exit  
Enter your choice: 5  
Exiting program.  


## Observation

The program successfully constructs a Binary Search Tree and accurately identifies the minimum and maximum values through traversal. The leftmost node represents the smallest element, while the rightmost node represents the largest. This implementation demonstrates efficient searching and ordered data representation using recursion and pointer manipulation in C++.