# Assignment 57: Faculty Database Using Hash Table with Linear Probing and Chaining With Replacement

---

## Title  
Simulation of Faculty Database Using Hash Table with Linear Probing and Chaining With Replacemen

---

## Aim  
To simulate a faculty database using a hash table and retrieve a particular faculty record by using MOD as the hash function with linear probing and chaining with replacement as the collision handling technique.

---

## Theory  

A hash table efficiently stores and retrieves records using keys, such as faculty IDs, with minimal time complexity. In this program, faculty records are stored using MOD-based hashing, and collisions are handled using linear probing with chaining and replacement.  

- The hash index is computed as `facultyID % tableSize`.  
- When a collision occurs, the chaining with replacement method ensures that the record that should ideally be in the current slot is placed there, while the displaced record is moved to the next available location found by linear probing.  
- Each record also maintains a chain index to link records logically within the table.  
- This ensures that records belonging to the same hash index remain connected, improving search performance.  
- Searching involves computing the hash index and following the chain links until the desired record is found or the chain ends.  
- The `Faculty` struct stores essential data such as faculty ID, name, department, and chain index.  
- Chaining with replacement minimizes clustering and maintains better locality than the without-replacement approach.  
- Hash tables provide **O(1)** average complexity for insertion and search, making them efficient and scalable for database applications.  

This method combines the advantages of linear probing and chaining while maintaining the logical grouping of records under their correct hash index.

---

## Algorithm  

1. Start the program.  
2. Define a `Faculty` struct with facultyID, name, department, and chain index.  
3. Input the size of the hash table.  
4. Initialize all entries as empty (`facultyID = -1`, `chain = -1`).  
5. For each faculty record:  
   - Compute `index = facultyID % tableSize`.  
   - If the slot is empty, insert directly.  
   - If occupied, apply linear probing with replacement:  
     - If the existing record’s hash index is different, replace it and relocate the displaced record.  
     - Otherwise, use linear probing to find the next available slot and link via chain.  
6. For searching, compute hash index, and follow the chain until found or chain ends.  
7. Display the faculty details if found; otherwise, show "Not found."  
8. Stop the program.  

---

## Code  

```cpp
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
```

## Sample Output

Enter size of hash table: 7  
Enter number of faculty records: 3  

Enter Faculty ID: 101  
Enter Name: ABC  
Enter Department: CSE  

Enter Faculty ID: 201  
Enter Name: XYZ  
Enter Department: ECE  

Enter Faculty ID: 302  
Enter Name: PQR  
Enter Department: IT  

Hash Table:
| Index | FacultyID | Name | Department | Chain |
|-------|------------|------|-------------|--------|
| 0 | -1 | - | - | -1 |
| 1 | 302 | PQR | IT | -1 |
| 2 | -1 | - | - | -1 |
| 3 | 101 | ABC | CSE | -1 |
| 4 | -1 | - | - | -1 |
| 5 | 201 | XYZ | ECE | -1 |
| 6 | -1 | - | - | -1 |

Enter Faculty ID to search: 302  

Faculty Record Found:
Faculty ID  : 302  
Name        : PQR  
Department  : IT


## Observation

The hash table using the MOD hash function with linear probing and chaining with replacement effectively maintains correct record placement and minimizes clustering. By replacing misplaced elements and linking related records, it ensures faster searches and more uniform data distribution. This technique combines efficient probing with structured chaining, providing a reliable and scalable solution for faculty database management.