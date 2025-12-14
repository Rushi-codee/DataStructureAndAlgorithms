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