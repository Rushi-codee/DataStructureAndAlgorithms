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
