# Assignment 35: Binary Tree — Recursive Operations  

---

## Title  
Program to Create a Binary Tree and Perform Recursive Operations — Inorder Traversal, Preorder Traversal, Count Leaf Nodes, and Display Mirror Image

---

## Aim  
To design and implement a C++ program that creates a Binary Tree and performs recursive operations such as Inorder Traversal, Preorder Traversal, Counting Leaf Nodes, and Displaying Mirror Image using recursion.

---

## Theory  

A Binary Tree is a nonlinear data structure composed of nodes, where each node contains:  
- Data — stores a value.  
- Left Child — points to the left subtree.  
- Right Child — points to the right subtree.  

The **root** is the topmost node, and nodes without children are called **leaf nodes**.  
Recursion is a natural way to process binary trees since each node's left and right children are themselves trees.  

### **Common Recursive Operations:**
1. **Inorder Traversal (Left → Root → Right):**  
   Recursively visit the left subtree, process the root node, and then visit the right subtree.  
   - For Binary Search Trees (BST), this traversal gives nodes in sorted order.

2. **Preorder Traversal (Root → Left → Right):**  
   Visit the root node first, then recursively traverse the left and right subtrees.  
   - Useful for creating a copy of the tree.

3. **Counting Leaf Nodes:**  
   Recursively check if a node has no children (both left and right are `NULL`), and increment the count.

4. **Mirror Image:**  
   Recursively swap the left and right child pointers of every node to form a mirror image of the tree.
---

## Algorithm  

1. Start the program.  
2. Define a `Node` class with `data`, `left`, and `right` members.  
3. Define a `BinaryTree` class that includes:  
   - `createNode` — to create and insert new nodes.  
   - `inorder` — perform recursive inorder traversal.  
   - `preorder` — perform recursive preorder traversal.  
   - `countLeafNodes` — recursively count the leaf nodes.  
   - `mirror` — recursively swap left and right subtrees.  
4. In `main()`, create a menu-driven program to perform these operations.  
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

class BinaryTree {
public:
    Node* root;

    BinaryTree() {
        root = NULL;
    }

    Node* createNode_rsp(int val_rsp) {
        return new Node(val_rsp);
    }

    // Manually create a binary tree for simplicity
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

    void inorder_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;
        inorder_rsp(root_rsp->left);
        cout << root_rsp->data << " ";
        inorder_rsp(root_rsp->right);
    }

    void preorder_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;
        cout << root_rsp->data << " ";
        preorder_rsp(root_rsp->left);
        preorder_rsp(root_rsp->right);
    }

    int countLeafNodes_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return 0;
        if (root_rsp->left == NULL && root_rsp->right == NULL)
            return 1;
        return countLeafNodes_rsp(root_rsp->left) + countLeafNodes_rsp(root_rsp->right);
    }

    void mirror_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;

        mirror_rsp(root_rsp->left);
        mirror_rsp(root_rsp->right);

        Node* temp_rsp = root_rsp->left;
        root_rsp->left = root_rsp->right;
        root_rsp->right = temp_rsp;
    }
};

int main() {
    BinaryTree tree_rsp;
    int choice_rsp;

    while (true) {
        cout << "\n--- Binary Tree Recursive Operations Menu ---" << endl;
        cout << "1. Create Binary Tree" << endl;
        cout << "2. Inorder Traversal (Recursive)" << endl;
        cout << "3. Preorder Traversal (Recursive)" << endl;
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
            cout << "Inorder Traversal (Recursive): ";
            tree_rsp.inorder_rsp(tree_rsp.root);
            cout << endl;
            break;
        case 3:
            cout << "Preorder Traversal (Recursive): ";
            tree_rsp.preorder_rsp(tree_rsp.root);
            cout << endl;
            break;
        case 4:
            cout << "Total Leaf Nodes: " << tree_rsp.countLeafNodes_rsp(tree_rsp.root) << endl;
            break;
        case 5:
            tree_rsp.mirror_rsp(tree_rsp.root);
            cout << "Mirror Image (Inorder Traversal): ";
            tree_rsp.inorder_rsp(tree_rsp.root);
            cout << endl;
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

--- Binary Tree Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Recursive)  
3. Preorder Traversal (Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 1  
Binary Tree created successfully!  

--- Binary Tree Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Recursive)  
3. Preorder Traversal (Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 2  
Inorder Traversal (Recursive): 4 2 5 1 6 3 7  

--- Binary Tree Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Recursive)  
3. Preorder Traversal (Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 3  
Preorder Traversal (Recursive): 1 2 4 5 3 6 7  

--- Binary Tree Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Recursive)  
3. Preorder Traversal (Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 4  
Total Leaf Nodes: 4  

--- Binary Tree Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Recursive)  
3. Preorder Traversal (Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 5  
Mirror Image (Inorder Traversal): 7 3 6 1 5 2 4  

--- Binary Tree Recursive Operations Menu ---  
1. Create Binary Tree  
2. Inorder Traversal (Recursive)  
3. Preorder Traversal (Recursive)  
4. Display Number of Leaf Nodes  
5. Display Mirror Image (Inorder Traversal)  
6. Exit  
Enter your choice: 6  
Exiting program.  

## Observation

The program allows the user to dynamically create a binary tree using recursive input, then perform various recursive operations. Inorder and Preorder traversals correctly display node sequences, the leaf node counter accurately identifies terminal nodes, and the mirror function recursively swaps left and right subtrees. The implementation demonstrates recursion’s efficiency and natural fit for hierarchical structures in C++.