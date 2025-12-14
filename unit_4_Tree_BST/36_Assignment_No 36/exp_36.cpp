#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string name_rsp;
    int marks_rsp;
    int roll_rsp;
    Node* left_rsp;
    Node* right_rsp;

    Node(string n_rsp, int m_rsp) {
        name_rsp = n_rsp;
        marks_rsp = m_rsp;
        roll_rsp = 0;
        left_rsp = right_rsp = NULL;
    }
};

class BST {
public:
    Node* root_rsp;
    int rollCounter_rsp;

    BST() {
        root_rsp = NULL;
        rollCounter_rsp = 1;
    }

    Node* insertStudent_rsp(Node* root_rsp, string name_rsp, int marks_rsp) {
        if (root_rsp == NULL)
            return new Node(name_rsp, marks_rsp);

        if (marks_rsp < root_rsp->marks_rsp)
            root_rsp->left_rsp = insertStudent_rsp(root_rsp->left_rsp, name_rsp, marks_rsp);
        else
            root_rsp->right_rsp = insertStudent_rsp(root_rsp->right_rsp, name_rsp, marks_rsp);

        return root_rsp;
    }

    void assignRollNumbers_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;

        assignRollNumbers_rsp(root_rsp->right_rsp); // Process higher marks first
        root_rsp->roll_rsp = rollCounter_rsp++;
        assignRollNumbers_rsp(root_rsp->left_rsp);
    }

    void displayStudents_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;
        displayStudents_rsp(root_rsp->right_rsp);
        cout << "Roll No: " << root_rsp->roll_rsp 
             << " | Name: " << root_rsp->name_rsp 
             << " | Marks: " << root_rsp->marks_rsp << endl;
        displayStudents_rsp(root_rsp->left_rsp);
    }
};

int main() {
    BST tree_rsp;
    int n_rsp;
    cout << "Enter number of students: ";
    cin >> n_rsp;

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        string name_rsp;
        int marks_rsp;
        cout << "\nEnter name of student " << i_rsp + 1 << ": ";
        cin >> name_rsp;
        cout << "Enter marks of " << name_rsp << ": ";
        cin >> marks_rsp;

        tree_rsp.root_rsp = tree_rsp.insertStudent_rsp(tree_rsp.root_rsp, name_rsp, marks_rsp);
    }

    tree_rsp.assignRollNumbers_rsp(tree_rsp.root_rsp);

    cout << "\n--- Student Roll Numbers ---\n";
    tree_rsp.displayStudents_rsp(tree_rsp.root_rsp);

    return 0;
}

