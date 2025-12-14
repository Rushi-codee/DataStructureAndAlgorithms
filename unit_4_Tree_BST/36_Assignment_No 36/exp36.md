# Assignment 36: Assign Roll Numbers Using Binary Search Tree  

---

## Title  
Program to Assign Roll Numbers to Students Based on Previous Year’s Results Using a Binary Search Tree (BST) 

---

## Aim  
To design and implement a C++ program that assigns roll numbers to students based on their previous year’s marks, such that the topper receives roll number 1. The program uses a Binary Search Tree (BST) to organize student marks and assign roll numbers dynamically.  

---

## Theory  

A Binary Search Tree (BST) is a binary tree in which each node has a key (here, the student’s marks), and it satisfies the property:  
- Left subtree contains nodes with keys less than the node’s key.  
- Right subtree contains nodes with keys greater than the node’s key.  

By storing student marks in a BST, we can traverse the tree **in descending order** to assign roll numbers: the student with the highest marks gets roll number 1, the next highest gets 2, and so on.  

**Inorder traversal** (Left → Root → Right) of a BST gives ascending order of marks. By using **reverse inorder traversal** (Right → Root → Left), we can process students from highest to lowest marks, making roll number assignment simple and efficient.  

---

## Algorithm  

1. Start the program.  
2. Define a `Node` class with `marks`, `name`, `left`, and `right` pointers.  
3. Define a `BST` class with functions:  
   - `insertStudent()` — insert a student into BST based on marks.  
   - `assignRollNumbers()` — traverse the BST in descending order and assign roll numbers.  
   - `displayStudents()` — display students with their roll numbers in descending marks order.  
4. Input the number of students and their **names and previous year’s marks**.  
5. Insert each student into the BST.  
6. Assign roll numbers using **reverse inorder traversal**.  
7. Display student names, marks, and roll numbers.  
8. Stop the program.  

---

## Code  

```cpp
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

        assignRollNumbers_rsp(root_rsp->right_rsp);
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
``` 

# Sample Output  

Enter number of students: 3  

Enter name of student 1: xyz  
Enter marks of xyz: 55  

Enter name of student 2: ABC  
Enter marks of ABC: 66  

Enter name of student 3: LMN  
Enter marks of LMN: 95  

--- Student Roll Numbers ---  
Roll No: 1 | Name: LMN | Marks: 95  
Roll No: 2 | Name: ABC | Marks: 66  
Roll No: 3 | Name: xyz | Marks: 55  

## Observation 

The program successfully organizes student marks using a Binary Search Tree and assigns roll numbers in descending order of marks, ensuring that the topper receives roll number 1. By using reverse inorder traversal, the roll numbers are assigned efficiently without sorting separately. The program dynamically handles any number of students, and the output clearly displays each student’s name, marks, and assigned roll number, demonstrating the correctness and effectiveness of the tree-based approach.