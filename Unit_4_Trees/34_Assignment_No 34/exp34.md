# Assignment 34: Binary Tree — Non-Recursive Operations  

---

## Title  
Program to Create a Binary Tree and Perform Non-Recursive Operations — Inorder Traversal, Preorder Traversal, Count Leaf Nodes, and Display Mirror Image

---

## Aim 
To design and implement a C++ program that creates a Binary Tree and performs non-recursive operations such as Inorder Traversa, Preorder Traversal, Counting Leaf Nodes, and Displaying Mirror Image.

---

## Theory  

A Binary Tree is a hierarchical data structure where each node contains data and two child pointers — left and right. Unlike a Binary Search Tree, a general binary tree does not follow any specific order among nodes.  

**Operations:**  
1. **Inorder Traversal (Non-Recursive):** Visit nodes in the order — Left, Root, Right using a stack.  
2. **Preorder Traversal (Non-Recursive):** Visit nodes in the order — Root, Left, Right using a stack.  
3. **Count Leaf Nodes:** Count nodes that have no children.  
4. **Mirror Image:** Interchange the left and right child pointers of all nodes to form a mirror image.

---

## Algorithm  

1. Start the program.  
2. Define a `Node` class with `data`, `left`, and `right` members.  
3. Define a `BinaryTree` class that includes:  
   - `createNode()` — to create and insert new nodes.  
   - `inorderNonRec()` — non-recursive inorder traversal using a stack.  
   - `preorderNonRec()` — non-recursive preorder traversal using a stack.  
   - `countLeafNodes()` — count and return the total number of leaf nodes.  
   - `mirror()` — swap left and right child pointers recursively.  
4. In `main()`, provide a menu-driven interface for user interaction.  
5. Stop the program.  

---

## Code  

```cpp
#include <iostream>
#include <stack>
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

class BinaryTree {
public:
    Node* root;

    BinaryTree() {
        root = NULL;
    }

    Node* createNode_rsp(int val_rsp) {
        return new Node(val_rsp);
    }


    void insert_rsp() {
        root = createNode_rsp(1);
        root->left = createNode_rsp(2);
        root->right = createNode_rsp(3);
        root->left->left = createNode_rsp(4);
        root->left->right = createNode_rsp(5);
        root->right->left = createNode_rsp(6);
        root->right->right = createNode_rsp(7);
        cout << "Binary Tree created successfully!" << endl;
    }

    void inorderNonRec_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;

        stack<Node*> st_rsp;
        Node* curr_rsp = root_rsp;

        cout << "Inorder Traversal (Non-Recursive): ";
        while (curr_rsp != NULL || !st_rsp.empty()) {
            while (curr_rsp != NULL) {
                st_rsp.push(curr_rsp);
                curr_rsp = curr_rsp->left;
            }
            curr_rsp = st_rsp.top();
            st_rsp.pop();
            cout << curr_rsp->data << " ";
            curr_rsp = curr_rsp->right;
        }
        cout << endl;
    }

    void preorderNonRec_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;

        stack<Node*> st_rsp;
        st_rsp.push(root_rsp);

        cout << "Preorder Traversal (Non-Recursive): ";
        while (!st_rsp.empty()) {
            Node* curr_rsp = st_rsp.top();
            st_rsp.pop();
            cout << curr_rsp->data << " ";

            if (curr_rsp->right)
                st_rsp.push(curr_rsp->right);
            if (curr_rsp->left)
                st_rsp.push(curr_rsp->left);
        }
        cout << endl;
    }

    int countLeafNodes_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return 0;

        int count_rsp = 0;
        stack<Node*> st_rsp;
        st_rsp.push(root_rsp);

        while (!st_rsp.empty()) {
            Node* curr_rsp = st_rsp.top();
            st_rsp.pop();

            if (curr_rsp->left == NULL && curr_rsp->right == NULL)
                count_rsp++;

            if (curr_rsp->right)
                st_rsp.push(curr_rsp->right);
            if (curr_rsp->left)
                st_rsp.push(curr_rsp->left);
        }

        return count_rsp;
    }

    void mirror_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;

        stack<Node*> st_rsp;
        st_rsp.push(root_rsp);

        while (!st_rsp.empty()) {
            Node* curr_rsp = st_rsp.top();
            st_rsp.pop();

            swap(curr_rsp->left, curr_rsp->right);

            if (curr_rsp->left)
                st_rsp.push(curr_rsp->left);
            if (curr_rsp->right)
                st_rsp.push(curr_rsp->right);
        }
    }
};

int main() {
    BinaryTree tree_rsp;
    int choice_rsp;

    while (true) {
        cout << "\n--- Binary Tree Non-Recursive Operations Menu ---" << endl;
        cout << "1. Create Binary Tree" << endl;
        cout << "2. Inorder Traversal (Non-Recursive)" << endl;
        cout << "3. Preorder Traversal (Non-Recursive)" << endl;
        cout << "4. Display Number of Leaf Nodes" << endl;
        cout << "5. Display Mirror Image (Inorder Traversal)" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice_rsp;

        switch (choice_rsp) {
        case 1:
            tree_rsp.insert_rsp();
            break;
        case 2:
            tree_rsp.inorderNonRec_rsp(tree_rsp.root);
            break;
        case 3:
            tree_rsp.preorderNonRec_rsp(tree_rsp.root);
            break;
        case 4:
            cout << "Total Leaf Nodes: " << tree_rsp.countLeafNodes_rsp(tree_rsp.root) << endl;
            break;
        case 5:
            tree_rsp.mirror_rsp(tree_rsp.root);
            cout << "Mirror Image (Inorder Traversal): ";
            tree_rsp.inorderNonRec_rsp(tree_rsp.root);
            break;
        case 6:
            cout << "Exiting program." << endl;
            return 0;
        default:
            cout << "Invalid choice! Try again." << endl;
        }
    }
}
```
# Sample Output  

--- Binary Tree Non-Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Non-Recursive)  
3. Preorder Traversal (Non-Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 1  
Binary Tree created successfully!  

--- Binary Tree Non-Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Non-Recursive)  
3. Preorder Traversal (Non-Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 2  
Inorder Traversal (Non-Recursive): 4 2 5 1 6 3 7  

--- Binary Tree Non-Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Non-Recursive)  
3. Preorder Traversal (Non-Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 3  
Preorder Traversal (Non-Recursive): 1 2 4 5 3 6 7  

--- Binary Tree Non-Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Non-Recursive)  
3. Preorder Traversal (Non-Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 4  
Total Leaf Nodes: 4  

--- Binary Tree Non-Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Non-Recursive)  
3. Preorder Traversal (Non-Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 5  
Mirror Image (Inorder Traversal): Inorder Traversal (Non-Recursive): 7 3 6 1 5 2 4  

--- Binary Tree Non-Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Non-Recursive)  
3. Preorder Traversal (Non-Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 6  
Exiting program.  


## Observation

This program successfully demonstrates non-recursive binary tree operations using stacks. The stack-based approach eliminates recursion and provides explicit control over traversal order. Inorder and Preorder traversals correctly display node sequences, leaf node counting identifies terminal nodes, and the mirror function effectively swaps child subtrees. The implementation shows how iterative logic can replicate recursive behavior while offering improved flexibility and stack-based memory management in C++.