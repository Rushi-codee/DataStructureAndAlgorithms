# Assignment 37: Operations on a Binary Search Tree (BST)  

---

## Title  
Program to Illustrate Operations on a Binary Search Tree (BST) Holding Numeric Keys — Insert, Delete, Find, Show

---

## Aim  
To design and implement a C++ program that performs basic operations on a BST with numeric keys, including Insertion, Deletion, Searching (Find), and Displaying the tree (Inorder Traversal).  

---

## Theory  

A Binary Search Tree (BST) is a binary tree in which each node has a numeric key and satisfies the property:  
- All keys in the left subtree are smaller than the node’s key.  
- All keys in the right subtree are larger than the node’s key.  

BSTs allow efficient searching, insertion, and deletion of keys. Insertion places a new key in its correct position maintaining the BST property. Deletion removes a key, handling three cases: leaf node, node with one child, and node with two children (replacing with inorder successor). Searching checks for the presence of a key, and Inorder Traversal displays keys in ascending order.  

---

## Algorithm  

1. Start the program.  
2. Define a `Node` class with `key`, `left`, and `right` pointers.  
3. Define a `BST` class with functions:  
   - `insert` — insert a numeric key into the BST.  
   - `delete` — delete a key from the BST.  
   - `find` — search for a key in the BST.  
   - `inorder` — display the BST keys in ascending order.  
4. Provide a **menu-driven interface** to perform operations.  
5. Accept user input for operations and execute accordingly.  
6. Stop the program.  

---

## Code  

```cpp
#include <iostream>
using namespace std;

class Node {
public:
    int key_rsp;
    Node* left_rsp;
    Node* right_rsp;

    Node(int k_rsp) {
        key_rsp = k_rsp;
        left_rsp = right_rsp = NULL;
    }
};

class BST {
public:
    Node* root_rsp;

    BST() {
        root_rsp = NULL;
    }

    Node* insert_rsp(Node* root_rsp, int key_rsp) {
        if (root_rsp == NULL)
            return new Node(key_rsp);

        if (key_rsp < root_rsp->key_rsp)
            root_rsp->left_rsp = insert_rsp(root_rsp->left_rsp, key_rsp);
        else if (key_rsp > root_rsp->key_rsp)
            root_rsp->right_rsp = insert_rsp(root_rsp->right_rsp, key_rsp);

        return root_rsp;
    }

    Node* findMin_rsp(Node* root_rsp) {
        while (root_rsp && root_rsp->left_rsp)
            root_rsp = root_rsp->left_rsp;
        return root_rsp;
    }

    Node* delete_rsp(Node* root_rsp, int key_rsp) {
        if (root_rsp == NULL)
            return NULL;

        if (key_rsp < root_rsp->key_rsp)
            root_rsp->left_rsp = delete_rsp(root_rsp->left_rsp, key_rsp);
        else if (key_rsp > root_rsp->key_rsp)
            root_rsp->right_rsp = delete_rsp(root_rsp->right_rsp, key_rsp);
        else {
         
            if (root_rsp->left_rsp == NULL) {
                Node* temp_rsp = root_rsp->right_rsp;
                delete root_rsp;
                return temp_rsp;
            } else if (root_rsp->right_rsp == NULL) {
                Node* temp_rsp = root_rsp->left_rsp;
                delete root_rsp;
                return temp_rsp;
            }

    
            Node* temp_rsp = findMin_rsp(root_rsp->right_rsp);
            root_rsp->key_rsp = temp_rsp->key_rsp;
            root_rsp->right_rsp = delete_rsp(root_rsp->right_rsp, temp_rsp->key_rsp);
        }
        return root_rsp;
    }

    bool find_rsp(Node* root_rsp, int key_rsp) {
        if (root_rsp == NULL)
            return false;
        if (root_rsp->key_rsp == key_rsp)
            return true;
        else if (key_rsp < root_rsp->key_rsp)
            return find_rsp(root_rsp->left_rsp, key_rsp);
        else
            return find_rsp(root_rsp->right_rsp, key_rsp);
    }

    void inorder_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;
        inorder_rsp(root_rsp->left_rsp);
        cout << root_rsp->key_rsp << " ";
        inorder_rsp(root_rsp->right_rsp);
    }
};

int main() {
    BST tree_rsp;
    int choice_rsp;

    while (true) {
        cout << "\n--- BST Operations Menu ---" << endl;
        cout << "1. Insert" << endl;
        cout << "2. Delete" << endl;
        cout << "3. Find" << endl;
        cout << "4. Show (Inorder Traversal)" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice_rsp;

        switch (choice_rsp) {
        case 1: {
            int key_rsp;
            cout << "Enter key to insert: ";
            cin >> key_rsp;
            tree_rsp.root_rsp = tree_rsp.insert_rsp(tree_rsp.root_rsp, key_rsp);
            break;
        }
        case 2: {
            int key_rsp;
            cout << "Enter key to delete: ";
            cin >> key_rsp;
            tree_rsp.root_rsp = tree_rsp.delete_rsp(tree_rsp.root_rsp, key_rsp);
            break;
        }
        case 3: {
            int key_rsp;
            cout << "Enter key to find: ";
            cin >> key_rsp;
            if (tree_rsp.find_rsp(tree_rsp.root_rsp, key_rsp))
                cout << "Key found in BST." << endl;
            else
                cout << "Key not found." << endl;
            break;
        }
        case 4:
            cout << "BST Inorder Traversal: ";
            tree_rsp.inorder_rsp(tree_rsp.root_rsp);
            cout << endl;
            break;
        case 5:
            cout << "Exiting program." << endl;
            return 0;
        default:
            cout << "Invalid choice! Try again." << endl;
        }
    }
}

```
# Sample Output  

--- BST Operations Menu ---  
1. Insert  
2. Delete  
3. Find  
4. Show (Inorder Traversal)  
5. Exit  
Enter your choice: 1  
Enter key to insert: 60  

--- BST Operations Menu ---  
1. Insert  
2. Delete  
3. Find  
4. Show (Inorder Traversal)  
5. Exit  
Enter your choice: 1  
Enter key to insert: 50  

--- BST Operations Menu ---  
1. Insert  
2. Delete  
3. Find  
4. Show (Inorder Traversal)  
5. Exit  
Enter your choice: 1  
Enter key to insert: 40  

--- BST Operations Menu ---  
1. Insert  
2. Delete  
3. Find  
4. Show (Inorder Traversal)  
5. Exit  
Enter your choice: 1  
Enter key to insert: 16  

--- BST Operations Menu ---  
1. Insert  
2. Delete  
3. Find  
4. Show (Inorder Traversal)  
5. Exit  
Enter your choice: 4  
BST Inorder Traversal: 16 40 50 60  

--- BST Operations Menu ---  
1. Insert  
2. Delete  
3. Find  
4. Show (Inorder Traversal)  
5. Exit  
Enter your choice: 3  
Enter key to find: 50  
Key found in BST.  

--- BST Operations Menu ---  
1. Insert  
2. Delete  
3. Find  
4. Show (Inorder Traversal)  
5. Exit  
Enter your choice: 2  
Enter key to delete: 40  

--- BST Operations Menu ---  
1. Insert  
2. Delete  
3. Find  
4. Show (Inorder Traversal)  
5. Exit  
Enter your choice: 4  
BST Inorder Traversal: 16 50 60  

--- BST Operations Menu ---  
1. Insert  
2. Delete  
3. Find  
4. Show (Inorder Traversal)  
5. Exit  
Enter your choice: 5  
Exiting program.


## Observation

The program correctly implements BST operations: insertion, deletion, searching, and inorder display. Nodes are inserted while maintaining BST properties, deletions handle all cases (leaf, one child, two children), and searching efficiently finds keys. Inorder traversal displays the keys in ascending order, demonstrating the BST structure and correctness of operations.