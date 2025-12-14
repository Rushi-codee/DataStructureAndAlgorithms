#include <iostream>
#include <list>
#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    float marks;
};

class HashTable {
    static const int tableSize = 10;
    list<Student> table[tableSize];

    int hashFunction_rsp(int key_rsp) {
        return key_rsp % tableSize;
    }

public:
    void insertStudent_rsp(int rollNo_rsp, string name_rsp, float marks_rsp) {
        int index_rsp = hashFunction_rsp(rollNo_rsp);
        Student newStudent_rsp = {rollNo_rsp, name_rsp, marks_rsp};
        table[index_rsp].push_back(newStudent_rsp);
        cout << "Student inserted successfully!\n";
    }

    void searchStudent_rsp(int rollNo_rsp) {
        int index_rsp = hashFunction_rsp(rollNo_rsp);
        for (auto &student_rsp : table[index_rsp]) {
            if (student_rsp.rollNo == rollNo_rsp) {
                cout << "Student Found:\n";
                cout << "Roll No: " << student_rsp.rollNo << "\n";
                cout << "Name: " << student_rsp.name << "\n";
                cout << "Marks: " << student_rsp.marks << "\n";
                return;
            }
        }
        cout << "Student not found.\n";
    }

    void deleteStudent_rsp(int rollNo_rsp) {
        int index_rsp = hashFunction_rsp(rollNo_rsp);
        for (auto it_rsp = table[index_rsp].begin(); it_rsp != table[index_rsp].end(); ++it_rsp) {
            if (it_rsp->rollNo == rollNo_rsp) {
                table[index_rsp].erase(it_rsp);
                cout << "Student deleted successfully!\n";
                return;
            }
        }
        cout << "Student not found.\n";
    }

    void displayTable_rsp() {
        for (int i_rsp = 0; i_rsp < tableSize; ++i_rsp) {
            cout << "Index " << i_rsp << ": ";
            for (auto &student_rsp : table[i_rsp]) {
                cout << " -> [Roll: " << student_rsp.rollNo 
                     << ", Name: " << student_rsp.name 
                     << ", Marks: " << student_rsp.marks << "]";
            }
            cout << "\n";
        }
    }
};

int main() {
    HashTable ht_rsp;
    int choice_rsp, rollNo_rsp;
    string name_rsp;
    float marks_rsp;

    while (true) {
        cout << "\n=== Student Database Menu ===\n";
        cout << "1. Insert Student\n2. Search Student\n3. Delete Student\n4. Display Table\n5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_rsp;

        switch (choice_rsp) {
            case 1:
                cout << "Enter Roll No: ";
                cin >> rollNo_rsp;
                cout << "Enter Name: ";
                cin >> name_rsp;
                cout << "Enter Marks: ";
                cin >> marks_rsp;
                ht_rsp.insertStudent_rsp(rollNo_rsp, name_rsp, marks_rsp);
                break;
            case 2:
                cout << "Enter Roll No to Search: ";
                cin >> rollNo_rsp;
                ht_rsp.searchStudent_rsp(rollNo_rsp);
                break;
            case 3:
                cout << "Enter Roll No to Delete: ";
                cin >> rollNo_rsp;
                ht_rsp.deleteStudent_rsp(rollNo_rsp);
                break;
            case 4:
                ht_rsp.displayTable_rsp();
                break;
            case 5:
                cout << "Exiting...\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
