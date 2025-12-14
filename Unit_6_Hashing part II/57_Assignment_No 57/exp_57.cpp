#include <iostream>
using namespace std;

struct Faculty {
    int facultyID;
    string name;
    string department;
    int chain;
};

int findEmpty_rsp(Faculty hashTable_rsp[], int size_rsp, int start_rsp) {
    int i_rsp = (start_rsp + 1) % size_rsp;
    while (hashTable_rsp[i_rsp].facultyID != -1 && i_rsp != start_rsp)
        i_rsp = (i_rsp + 1) % size_rsp;
    return (i_rsp == start_rsp) ? -1 : i_rsp;
}

void insertFaculty_rsp(Faculty hashTable_rsp[], int size_rsp, Faculty faculty_rsp) {
    int index_rsp = faculty_rsp.facultyID % size_rsp;

    if (hashTable_rsp[index_rsp].facultyID == -1) {
        hashTable_rsp[index_rsp] = faculty_rsp;
        return;
    }

    int existingHash_rsp = hashTable_rsp[index_rsp].facultyID % size_rsp;
    if (existingHash_rsp != index_rsp) {
        int newIndex_rsp = findEmpty_rsp(hashTable_rsp, size_rsp, index_rsp);
        if (newIndex_rsp == -1) {
            cout << "Hash table full! Cannot insert " << faculty_rsp.facultyID << endl;
            return;
        }

        hashTable_rsp[newIndex_rsp] = hashTable_rsp[index_rsp];
        hashTable_rsp[index_rsp] = faculty_rsp;

        for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++) {
            if (hashTable_rsp[i_rsp].chain == index_rsp)
                hashTable_rsp[i_rsp].chain = newIndex_rsp;
        }
        return;
    }

    int newIndex_rsp = findEmpty_rsp(hashTable_rsp, size_rsp, index_rsp);
    if (newIndex_rsp == -1) {
        cout << "Hash table full! Cannot insert " << faculty_rsp.facultyID << endl;
        return;
    }

    int temp_rsp = index_rsp;
    while (hashTable_rsp[temp_rsp].chain != -1)
        temp_rsp = hashTable_rsp[temp_rsp].chain;

    hashTable_rsp[temp_rsp].chain = newIndex_rsp;
    hashTable_rsp[newIndex_rsp] = faculty_rsp;
}

Faculty* searchFaculty_rsp(Faculty hashTable_rsp[], int size_rsp, int id_rsp) {
    int index_rsp = id_rsp % size_rsp;
    int temp_rsp = index_rsp;

    while (temp_rsp != -1) {
        if (hashTable_rsp[temp_rsp].facultyID == id_rsp)
            return &hashTable_rsp[temp_rsp];
        temp_rsp = hashTable_rsp[temp_rsp].chain;
    }
    return nullptr;
}

void displayTable_rsp(Faculty hashTable_rsp[], int size_rsp) {
    cout << "\nIndex\tFacultyID\tName\t\tDepartment\tChain\n";
    cout << "-------------------------------------------------------------\n";
    for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++) {
        cout << i_rsp << "\t" 
             << hashTable_rsp[i_rsp].facultyID << "\t\t"
             << (hashTable_rsp[i_rsp].facultyID == -1 ? "-" : hashTable_rsp[i_rsp].name)
             << "\t\t"
             << (hashTable_rsp[i_rsp].facultyID == -1 ? "-" : hashTable_rsp[i_rsp].department)
             << "\t\t"
             << hashTable_rsp[i_rsp].chain << endl;
    }
}

int main() {
    int size_rsp, n_rsp;
    cout << "Enter size of hash table: ";
    cin >> size_rsp;

    Faculty hashTable_rsp[size_rsp];
    for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++) {
        hashTable_rsp[i_rsp].facultyID = -1;
        hashTable_rsp[i_rsp].chain = -1;
    }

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
        faculty_rsp.chain = -1;

        insertFaculty_rsp(hashTable_rsp, size_rsp, faculty_rsp);
    }

    displayTable_rsp(hashTable_rsp, size_rsp);

    int id_rsp;
    cout << "\nEnter Faculty ID to search: ";
    cin >> id_rsp;

    Faculty* result_rsp = searchFaculty_rsp(hashTable_rsp, size_rsp, id_rsp);
    if (result_rsp != nullptr) {
        cout << "\nFaculty record found:\n";
        cout << "Faculty ID  : " << result_rsp->facultyID << endl;
        cout << "Name        : " << result_rsp->name << endl;
        cout << "Department  : " << result_rsp->department << endl;
    } else {
        cout << "\nFaculty with ID " << id_rsp << " not found.\n";
    }

    return 0;
}
