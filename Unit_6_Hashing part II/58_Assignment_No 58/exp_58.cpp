#include <iostream>
#include <cmath>
using namespace std;

struct Employee {
    int empID;
    string name;
    string department;
};

int midSquareHash_rsp(int key_rsp, int size_rsp) {
    long long square_rsp = (long long)key_rsp * key_rsp;
    int mid_rsp = (square_rsp / 100) % 1000; 
    return mid_rsp % size_rsp;
}

void insertEmployee_rsp(Employee hashTable_rsp[], int size_rsp, Employee emp_rsp) {
    int index_rsp = midSquareHash_rsp(emp_rsp.empID, size_rsp);
    int start_rsp = index_rsp;

    while (hashTable_rsp[index_rsp].empID != -1) {
        index_rsp = (index_rsp + 1) % size_rsp;
        if (index_rsp == start_rsp) {
            cout << "Hash table full! Cannot insert " << emp_rsp.empID << endl;
            return;
        }
    }
    hashTable_rsp[index_rsp] = emp_rsp;
}

Employee* searchEmployee_rsp(Employee hashTable_rsp[], int size_rsp, int id_rsp) {
    int index_rsp = midSquareHash_rsp(id_rsp, size_rsp);
    int start_rsp = index_rsp;

    while (hashTable_rsp[index_rsp].empID != -1) {
        if (hashTable_rsp[index_rsp].empID == id_rsp)
            return &hashTable_rsp[index_rsp];
        index_rsp = (index_rsp + 1) % size_rsp;
        if (index_rsp == start_rsp)
            break;
    }
    return nullptr;
}

void displayTable_rsp(Employee hashTable_rsp[], int size_rsp) {
    cout << "\nIndex\tEmployeeID\tName\t\tDepartment\n";
    cout << "------------------------------------------------\n";
    for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++) {
        cout << i_rsp << "\t" 
             << hashTable_rsp[i_rsp].empID << "\t\t"
             << (hashTable_rsp[i_rsp].empID == -1 ? "-" : hashTable_rsp[i_rsp].name)
             << "\t\t"
             << (hashTable_rsp[i_rsp].empID == -1 ? "-" : hashTable_rsp[i_rsp].department)
             << endl;
    }
}

int main() {
    int size_rsp, n_rsp;
    cout << "Enter size of hash table: ";
    cin >> size_rsp;

    Employee hashTable_rsp[size_rsp];
    for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++)
        hashTable_rsp[i_rsp].empID = -1;

    cout << "Enter number of employees: ";
    cin >> n_rsp;

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        Employee emp_rsp;
        cout << "\nEnter Employee ID: ";
        cin >> emp_rsp.empID;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, emp_rsp.name);
        cout << "Enter Department: ";
        getline(cin, emp_rsp.department);

        insertEmployee_rsp(hashTable_rsp, size_rsp, emp_rsp);
    }

    displayTable_rsp(hashTable_rsp, size_rsp);

    int id_rsp;
    cout << "\nEnter Employee ID to search: ";
    cin >> id_rsp;

    Employee* result_rsp = searchEmployee_rsp(hashTable_rsp, size_rsp, id_rsp);
    if (result_rsp != nullptr) {
        cout << "\nEmployee record found:\n";
        cout << "Employee ID : " << result_rsp->empID << endl;
        cout << "Name        : " << result_rsp->name << endl;
        cout << "Department  : " << result_rsp->department << endl;
    } else {
        cout << "\nEmployee with ID " << id_rsp << " not found.\n";
    }

    return 0;
}
