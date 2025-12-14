#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int empId_rsp;
    string name_rsp;
    double salary_rsp;
    Node* left_rsp;
    Node* right_rsp;

    Node(int id_rsp, string n_rsp, double s_rsp) {
        empId_rsp = id_rsp;
        name_rsp = n_rsp;
        salary_rsp = s_rsp;
        left_rsp = right_rsp = NULL;
    }
};

class BST {
public:
    Node* root_rsp;

    BST() {
        root_rsp = NULL;
    }

    Node* insertEmployee_rsp(Node* root_rsp, int empId_rsp, string name_rsp, double salary_rsp) {
        if (root_rsp == NULL)
            return new Node(empId_rsp, name_rsp, salary_rsp);

        if (empId_rsp < root_rsp->empId_rsp)
            root_rsp->left_rsp = insertEmployee_rsp(root_rsp->left_rsp, empId_rsp, name_rsp, salary_rsp);
        else if (empId_rsp > root_rsp->empId_rsp)
            root_rsp->right_rsp = insertEmployee_rsp(root_rsp->right_rsp, empId_rsp, name_rsp, salary_rsp);

        return root_rsp;
    }

    Node* searchEmployee_rsp(Node* root_rsp, int empId_rsp) {
        if (root_rsp == NULL || root_rsp->empId_rsp == empId_rsp)
            return root_rsp;

        if (empId_rsp < root_rsp->empId_rsp)
            return searchEmployee_rsp(root_rsp->left_rsp, empId_rsp);
        else
            return searchEmployee_rsp(root_rsp->right_rsp, empId_rsp);
    }

    void inorder_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;
        inorder_rsp(root_rsp->left_rsp);
        cout << "Employee ID: " << root_rsp->empId_rsp 
             << " | Name: " << root_rsp->name_rsp 
             << " | Salary: " << root_rsp->salary_rsp << endl;
        inorder_rsp(root_rsp->right_rsp);
    }
};

int main() {
    BST tree_rsp;
    int n_rsp;
    cout << "Enter number of employees: ";
    cin >> n_rsp;

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        int empId_rsp;
        string name_rsp;
        double salary_rsp;
        cout << "\nEnter Employee ID: ";
        cin >> empId_rsp;
        cin.ignore(); 
        cout << "Enter Employee Name: ";
        getline(cin, name_rsp);
        cout << "Enter Employee Salary: ";
        cin >> salary_rsp;

        tree_rsp.root_rsp = tree_rsp.insertEmployee_rsp(tree_rsp.root_rsp, empId_rsp, name_rsp, salary_rsp);
    }

    int searchId_rsp;
    cout << "\nEnter Employee ID to search: ";
    cin >> searchId_rsp;

    Node* emp_rsp = tree_rsp.searchEmployee_rsp(tree_rsp.root_rsp, searchId_rsp);
    if (emp_rsp != NULL)
        cout << "Employee Found: ID=" << emp_rsp->empId_rsp << ", Name=" << emp_rsp->name_rsp 
             << ", Salary=" << emp_rsp->salary_rsp << endl;
    else
        cout << "Employee with ID " << searchId_rsp << " not found." << endl;

    cout << "\n--- All Employees Sorted by ID ---\n";
    tree_rsp.inorder_rsp(tree_rsp.root_rsp);

    return 0;
}
