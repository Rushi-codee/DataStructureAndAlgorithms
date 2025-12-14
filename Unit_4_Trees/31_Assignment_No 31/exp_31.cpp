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
