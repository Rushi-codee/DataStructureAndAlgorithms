# Assignment 32: Binary Search Tree (BST) Operations  

---

## Title  
Program to perform Binary Search Tree (BST) operations — Count Nodes, Compute Height, and Display Mirror Image

---

## Aim  
To design and implement a C++ program that performs Binary Search Tree (BST) operations such as counting the total number of nodes, computing the height of the tree, and displaying the mirror image of the tree.

---

## Theory  

A Binary Search Tree (BST) is a data structure in which each node contains data, a pointer to the left child, and a pointer to the right child.  
It satisfies the property that:  
- The value of every node in the left subtree is less than the parent node.  
- The value of every node in the right subtree is greater than the parent node.  

**Operations:**  
1. **Count Nodes:** Count all nodes in the BST using recursion.  
2. **Compute Height:** The height of a BST is the number of edges in the longest path from the root to a leaf.  
3. **Mirror Image:** Create a mirror image of the tree by swapping left and right child pointers recursively.  

---

## Algorithm  

1. Start the program.  
2. Define a `Node` class with `data`, `left`, and `right` members.  
3. Define a `BST` class containing:  
   - `insertNode()` — insert a new node maintaining BST property.  
   - `countNodes()` — recursively count the total number of nodes.  
   - `height()` — compute the height of the BST recursively.  
   - `mirror()` — create a mirror image by swapping left and right children.  
   - `inorder()` — display the tree contents using inorder traversal.  
4. In `main()`, use a menu-driven program to perform these operations.  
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

    int countNodes_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return 0;
        return 1 + countNodes_rsp(root_rsp->left) + countNodes_rsp(root_rsp->right);
    }

    int height_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return 0;
        int leftHeight_rsp = height_rsp(root_rsp->left);
        int rightHeight_rsp = height_rsp(root_rsp->right);
        return max(leftHeight_rsp, rightHeight_rsp) + 1;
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
        cout << "2. Count Total Nodes" << endl;
        cout << "3. Compute Height of BST" << endl;
        cout << "4. Display Mirror Image (Inorder Traversal)" << endl;
        cout << "5. Display Original Tree (Inorder Traversal)" << endl;
        cout << "6. Exit" << endl;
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
            cout << "Total number of nodes: " << bst_rsp.countNodes_rsp(bst_rsp.root) << endl;
            break;
        case 3:
            cout << "Height of BST: " << bst_rsp.height_rsp(bst_rsp.root) << endl;
            break;
        case 4:
            bst_rsp.mirror_rsp(bst_rsp.root);
            cout << "Mirror image (Inorder Traversal): ";
            bst_rsp.inorder_rsp(bst_rsp.root);
            cout << endl;
            break;
        case 5:
            cout << "Original tree (Inorder Traversal): ";
            bst_rsp.inorder_rsp(bst_rsp.root);
            cout << endl;
            break;
        case 6:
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
2. Count Total Nodes  
3. Compute Height of BST  
4. Display Mirror Image (Inorder Traversal)  
5. Display Original Tree (Inorder Traversal)  
6. Exit  
Enter your choice: 1  
Enter value to insert: 45  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Count Total Nodes  
3. Compute Height of BST  
4. Display Mirror Image (Inorder Traversal)  
5. Display Original Tree (Inorder Traversal)  
6. Exit  
Enter your choice: 1  
Enter value to insert: 33  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Count Total Nodes  
3. Compute Height of BST  
4. Display Mirror Image (Inorder Traversal)  
5. Display Original Tree (Inorder Traversal)  
6. Exit  
Enter your choice: 1  
Enter value to insert: 31  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Count Total Nodes  
3. Compute Height of BST  
4. Display Mirror Image (Inorder Traversal)  
5. Display Original Tree (Inorder Traversal)  
6. Exit  
Enter your choice: 1  
Enter value to insert: 21  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Count Total Nodes  
3. Compute Height of BST  
4. Display Mirror Image (Inorder Traversal)  
5. Display Original Tree (Inorder Traversal)  
6. Exit  
Enter your choice: 1  
Enter value to insert: 88  
Node inserted successfully.  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Count Total Nodes  
3. Compute Height of BST  
4. Display Mirror Image (Inorder Traversal)  
5. Display Original Tree (Inorder Traversal)  
6. Exit  
Enter your choice: 2  
Total number of nodes: 5  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Count Total Nodes  
3. Compute Height of BST  
4. Display Mirror Image (Inorder Traversal)  
5. Display Original Tree (Inorder Traversal)  
6. Exit  
Enter your choice: 3  
Height of BST: 4  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Count Total Nodes  
3. Compute Height of BST  
4. Display Mirror Image (Inorder Traversal)  
5. Display Original Tree (Inorder Traversal)  
6. Exit  
Enter your choice: 4  
Mirror image (Inorder Traversal): 88 45 33 31 21  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Count Total Nodes  
3. Compute Height of BST  
4. Display Mirror Image (Inorder Traversal)  
5. Display Original Tree (Inorder Traversal)  
6. Exit  
Enter your choice: 5  
Original tree (Inorder Traversal): 88 45 33 31 21  

--- Binary Search Tree Menu ---  
1. Insert Node  
2. Count Total Nodes  
3. Compute Height of BST  
4. Display Mirror Image (Inorder Traversal)  
5. Display Original Tree (Inorder Traversal)  
6. Exit  
Enter your choice: 6  
Exiting program.  

## Observation

The Binary Search Tree program correctly performs node counting, height computation, and mirror image generation while maintaining the BST property. The recursive approach simplifies traversal and structural manipulation, ensuring efficient computation of height and total nodes. The mirror image function successfully reverses the structure by swapping left and right child nodes, providing a clear understanding of tree symmetry in C++.