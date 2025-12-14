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
