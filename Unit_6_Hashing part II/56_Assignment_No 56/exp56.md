# Assignment 56: Faculty Database Using Hash Table with Linear Probing and Chaining Without Replacement

---

## Title  
Simulation of Faculty Database Using Hash Table with Linear Probing and Chaining Without Replacement

---

## Aim  
To simulate a faculty database using a hash table and retrieve faculty records by applying the divide (MOD) hash function with linear probing and chaining without replacement as the collision handling technique.

---

## Theory  

A hash table stores data in key–value form, providing fast insertion and search operations. In this assignment, each faculty record is stored using faculty ID as the key, and collisions are resolved using linear probing with chaining without replacemen.  

- The divide (MOD) hash function is used to compute the index as `facultyID % tableSize`.  
- When a collision occurs, linear probing searches for the next available slot.  
- In the without replacement method, the collided record stays in its original position, and the new record is placed in the next free slot.  
- Each record keeps track of the next linked record using a chain index, forming a logical chain within the array.  
- Searching involves computing the hash index, following the chain links until the record is found or the chain ends.  
- The `Faculty` struct stores essential information like faculty ID, name, department, and a link to the next element.  
- This method avoids moving existing elements, preserves primary locations, and maintains efficient search paths.  
- Hash tables with chaining without replacement are effective for moderate loads and maintain good average-case performance.  

This approach provides a structured, efficient, and realistic method for managing faculty data using hashing techniques.

---

## Algorithm  

1. Start the program.  
2. Define a `Faculty` struct with facultyID, name, department, and chain index.  
3. Input the size of the hash table.  
4. Initialize all entries as empty with `facultyID = -1` and `chain = -1`.  
5. For each faculty record:  
   - Compute index = `facultyID % size`.  
   - If the slot is empty, insert directly.  
   - If occupied, find the next free slot using linear probing and update chain links accordingly (without replacement).  
6. For searching, compute index = `facultyID % size`, and follow the chain until the record is found or end of chain.  
7. Display faculty details if found; otherwise, show “Not found.”  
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

void insertFaculty_rsp(Faculty hashTable_rsp[], int size_rsp, Faculty faculty_rsp) {
    int index_rsp = faculty_rsp.facultyID % size_rsp;

    if (hashTable_rsp[index_rsp].facultyID == -1) {
        hashTable_rsp[index_rsp] = faculty_rsp;
        return;
    }

    int start_rsp = index_rsp;
    int newIndex_rsp = (index_rsp + 1) % size_rsp;
    while (hashTable_rsp[newIndex_rsp].facultyID != -1 && newIndex_rsp != start_rsp) {
        newIndex_rsp = (newIndex_rsp + 1) % size_rsp;
    }

    if (newIndex_rsp == start_rsp) {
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
Enter Name: XYZ  
Enter Department: CSE  

Enter Faculty ID: 201  
Enter Name: PQR  
Enter Department: IT  

Enter Faculty ID: 302  
Enter Name: ABC  
Enter Department: ECE  

Hash Table:

| Index | FacultyID | Name | Department | Chain |
|-------|------------|------|-------------|--------|
| 0 | -1 | - | - | -1 |
| 1 | 302 | ABC | ECE | -1 |
| 2 | -1 | - | - | -1 |
| 3 | 101 | XYZ | CSE | -1 |
| 4 | -1 | - | - | -1 |
| 5 | 201 | PQR | IT | -1 |
| 6 | -1 | - | - | -1 |

Enter Faculty ID to search: 302  

Faculty Record Found:
Faculty ID  : 302  
Name        : ABC  
Department  : ECE

## Observation

The hash table using the divide hash function with linear probing and chaining without replacement efficiently handles collisions and preserves original record positions. Logical links between records maintain proper access order, ensuring quick retrieval and structured storage. This technique combines the benefits of probing and chaining, making it suitable for efficient faculty data management.