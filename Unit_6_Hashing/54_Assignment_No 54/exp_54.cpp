#include <iostream>
using namespace std;

struct Student {
    int rollNumber;
    string name;
    float marks;
};

struct Node {
    Student data;
    Node* next;
};


void insertStudent_rsp(Node* hashTable[], int size_rsp, Student student_rsp) {
    int index_rsp = student_rsp.rollNumber % size_rsp;
    Node* newNode_rsp = new Node;
    newNode_rsp->data = student_rsp;
    newNode_rsp->next = hashTable[index_rsp];
    hashTable[index_rsp] = newNode_rsp;
}

Student* searchStudent_rsp(Node* hashTable[], int size_rsp, int roll_rsp) {
    int index_rsp = roll_rsp % size_rsp;
    Node* temp_rsp = hashTable[index_rsp];
    while (temp_rsp != nullptr) {
        if (temp_rsp->data.rollNumber == roll_rsp)
            return &temp_rsp->data;
        temp_rsp = temp_rsp->next;
    }
    return nullptr; 
}

void displayStudent_rsp(Student* student_rsp) {
    cout << "Roll Number: " << student_rsp->rollNumber << endl;
    cout << "Name       : " << student_rsp->name << endl;
    cout << "Marks      : " << student_rsp->marks << endl;
}

int main() {
    int size_rsp, n_rsp;
    cout << "Enter size of hash table: ";
    cin >> size_rsp;

    Node* hashTable[size_rsp];
    for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++)
        hashTable[i_rsp] = nullptr;

    cout << "Enter number of students: ";
    cin >> n_rsp;

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        Student student_rsp;
        cout << "\nEnter roll number for student " << i_rsp + 1 << ": ";
        cin >> student_rsp.rollNumber;
        cin.ignore();
        cout << "Enter name for student " << i_rsp + 1 << ": ";
        getline(cin, student_rsp.name);
        cout << "Enter marks for student " << i_rsp + 1 << ": ";
        cin >> student_rsp.marks;

        insertStudent_rsp(hashTable, size_rsp, student_rsp);
    }

    int roll_rsp;
    cout << "\nEnter roll number to search: ";
    cin >> roll_rsp;

    Student* result_rsp = searchStudent_rsp(hashTable, size_rsp, roll_rsp);
    if (result_rsp != nullptr) {
        cout << "\nStudent record found:\n";
        displayStudent_rsp(result_rsp);
    } else {
        cout << "\nStudent with roll number " << roll_rsp << " not found.\n";
    }

    return 0;
}