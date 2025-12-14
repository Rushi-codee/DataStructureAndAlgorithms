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
