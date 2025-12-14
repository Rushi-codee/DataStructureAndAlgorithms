#include <iostream>
using namespace std;

struct Faculty {
    int facultyID;
    string name;
    string department;
};

void insertFaculty_rsp(Faculty hashTable_rsp[], int size_rsp, Faculty faculty_rsp) {
    int index_rsp = faculty_rsp.facultyID % size_rsp;
    int originalIndex_rsp = index_rsp;

    while (hashTable_rsp[index_rsp].facultyID != -1) {
        index_rsp = (index_rsp + 1) % size_rsp;
        if (index_rsp == originalIndex_rsp) { 
            cout << "Hash table full! Cannot insert " << faculty_rsp.facultyID << endl;
            return;
        }
    }
    hashTable_rsp[index_rsp] = faculty_rsp;
}


Faculty* searchFaculty_rsp(Faculty hashTable_rsp[], int size_rsp, int id_rsp) {
    int index_rsp = id_rsp % size_rsp;
    int originalIndex_rsp = index_rsp;

    while (hashTable_rsp[index_rsp].facultyID != -1) {
        if (hashTable_rsp[index_rsp].facultyID == id_rsp)
            return &hashTable_rsp[index_rsp];
        index_rsp = (index_rsp + 1) % size_rsp;
        if (index_rsp == originalIndex_rsp)
            break; 
    }
    return nullptr; 
}

void displayFaculty_rsp(Faculty* faculty_rsp) {
    cout << "Faculty ID  : " << faculty_rsp->facultyID << endl;
    cout << "Name        : " << faculty_rsp->name << endl;
    cout << "Department  : " << faculty_rsp->department << endl;
}

int main() {
    int size_rsp, n_rsp;
    cout << "Enter size of hash table: ";
    cin >> size_rsp;

    Faculty hashTable_rsp[size_rsp];

    for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++)
        hashTable_rsp[i_rsp].facultyID = -1;

    cout << "Enter number of faculty records: ";
    cin >> n_rsp;

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        Faculty faculty_rsp;
        cout << "\nEnter Faculty ID: ";
        cin >> faculty_rsp.facultyID;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, faculty_rsp.name);
        cout << "Enter Department: ";
        getline(cin, faculty_rsp.department);

        insertFaculty_rsp(hashTable_rsp, size_rsp, faculty_rsp);
    }

    int id_rsp;
    cout << "\nEnter Faculty ID to search: ";
    cin >> id_rsp;

    Faculty* result_rsp = searchFaculty_rsp(hashTable_rsp, size_rsp, id_rsp);
    if (result_rsp != nullptr) {
        cout << "\nFaculty record found:\n";
        displayFaculty_rsp(result_rsp);
    } else {
        cout << "\nFaculty with ID " << id_rsp << " not found.\n";
    }

    return 0;
}
