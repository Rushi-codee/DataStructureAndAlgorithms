# Assignment 55: Faculty Database Using Hash Table with Linear Probing

---

## Title  
Simulation of Faculty Database Using Hash Table with Linear Probing

---

## Aim  
To simulate a faculty database using a hash table and retrieve a faculty member’s record efficiently by using MOD as the hash function and linear probing for collision handling.

---

### Theory  

A hash table provides fast storage and retrieval of records using faculty IDs as keys, with collisions handled by linear probing.  

- Each faculty ID is mapped to an index using a MOD-based hash function.  
- If a slot is occupied, linear probing searches sequentially for the next empty position.  
- Searching involves computing the hash index and checking consecutive slots until the record is found or an empty slot is reached.  
- The `Faculty` struct groups related data (ID, name, department) for clarity and maintainability.  
- Linear probing is simple to implement and effective for moderate table loads.  
- Proper table sizing helps reduce clustering and maintains efficient performance.  
- Hash tables allow average-case O(1) insertion and search, making the system fast and scalable.  

This method provides a practical and organized way to manage faculty records efficiently.


---

## Algorithm  

1. Start the program.  
2. Define a `Faculty` struct with facultyID, name, department.  
3. Input the size of the hash table.  
4. Initialize the hash table array to store faculty records.  
5. Input number of faculty records and their details.  
6. Insert each record into the hash table:  
   - Compute index using `facultyID % tableSize`.  
   - If collision occurs, use linear probing to find the next empty slot.  
7. Ask the user for a faculty ID to search.  
8. Compute hash index and check sequentially using linear probing.  
9. If found, display the faculty record; otherwise, display "Not found".  
10. Stop the program.  

---

## Code  

```cpp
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

```

## Sample Output

Enter size of hash table: 6  
Enter number of faculty records: 3  

Enter Faculty ID: 101  
Enter Name: XYZ  
Enter Department: CSE  

Enter Faculty ID: 201  
Enter Name: LMN  
Enter Department: IT  

Enter Faculty ID: 302  
Enter Name: ABC  
Enter Department: ECE  

Enter Faculty ID to search: 101  

Faculty Record Found:
Faculty ID  : 101  
Name        : XYZ  
Department  : CSE


## Observation

The hash table with linear probing allows fast insertion and retrieval of faculty records by faculty ID. Collisions are resolved efficiently without overwriting data, and MOD-based hashing distributes records across the table. This simulation demonstrates a practical, scalable, and organized approach for managing faculty information and highlights the advantages of hash tables over simple arrays or sequential searches.