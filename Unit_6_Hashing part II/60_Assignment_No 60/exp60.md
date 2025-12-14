# Assignment 60: Smart College Placement Portal Using Advanced Hashing

---

## Title  
Design and implement a smart college placement portal that uses advanced hashing techniques to efficiently manage student placement records with high performance and low collision probability, even under dynamic data growth.

---

## Aim  
To design and implement a placement portal that stores student placement records using an advanced hash table (double hashing + dynamic resizing / rehashing). The system should support insertion, search, deletion, and display while maintaining high performance as data grows.

---

### Theory  

A hash table efficiently stores and retrieves student placement data in constant average time.  
In this system, advanced hashing ensures low collision probability and scalability as records grow dynamically.  

- The double hashing method uses two hash functions to calculate probe positions:  
  - Primary hash: determines the base index.  
  - Secondary hash: determines the step size for probing.  
  - This combination minimizes clustering and ensures even distribution of records.  
- The load factor (ratio of records to table size) is monitored, and when it exceeds a threshold (like 0.7), dynamic resizing (rehashing)doubles the table size and reinserts records to maintain performance.  
- Tombstones (deleted markers) allow deletions without breaking probe sequences, ensuring correctness in future searches.  
- Each record (student) contains key details such as roll number, name, branch, CGPA, and placed company.  
- Double hashing provides better collision handling than linear or quadratic probing, and rehashing ensures the table remains efficient under heavy load.  

This technique provides high-speed search, insertion, and deletion operations with low memory waste, making it ideal for modern dynamic systems like college placement portals.


---

## Algorithm  

1. Start the program.  
2. Define `Student` struct with `roll`, `name`, `branch`, `cgpa`, `company`.  
3. Use an open-address hash table with arrays/vectors: `table`, `status` (0=EMPTY,1=OCCUPIED,2=DELETED).  
4. Primary hash: `h1(key) = key % tableSize`.  
5. Secondary hash: `h2(key) = 1 + (key % (tableSize - 1))`.  
6. Probe sequence: `index = (h1 + i * h2) % tableSize` for i = 0,1,2... (double hashing).  
7. On insert: if loadFactor > threshold (e.g., 0.7) → rehash (resize to next prime roughly 2×) and reinsert existing records.  
8. On search/delete: probe using same double-hash sequence until record is found or an EMPTY slot encountered (stop). For delete: mark as DELETED (tombstone).  
9. Display: iterate table and show OCCUPIED entries.  
10. Stop the program.

---

## Code  

```cpp

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
using namespace std;

struct Student {
    int roll;
    string name;
    string branch;
    float cgpa;
    string company;
};

class HashTable {
private:
    vector<Student> table;
    vector<int> status; 
    int capacity;
    int count; 

    bool isPrime(int n) {
        if (n <= 1) return false;
        if (n <= 3) return true;
        if (n % 2 == 0) return false;
        for (int i = 3; i <= sqrt(n); i += 2)
            if (n % i == 0) return false;
        return true;
    }

    int nextPrime_rsp(int n) {
        while (!isPrime(n)) n++;
        return n;
    }

    int primaryHash_rsp(int key) {
        return key % capacity;
    }

    int secondaryHash_rsp(int key) {
        return 1 + (key % (capacity - 1));
    }

    void rehash_rsp() {
        int oldCap = capacity;
        int newCap = nextPrime_rsp(capacity * 2);
        vector<Student> oldTable = table;
        vector<int> oldStatus = status;

        table.clear();
        status.clear();
        table.resize(newCap);
        status.resize(newCap, 0);
        capacity = newCap;
        count = 0;

        for (int i = 0; i < oldCap; ++i) {
            if (oldStatus[i] == 1) {
                insert_rsp(oldTable[i]);
            }
        }
    }

public:
    HashTable(int initialSize = 11) {
        capacity = nextPrime_rsp(initialSize);
        table.resize(capacity);
        status.assign(capacity, 0);
        count = 0;
    }

    float loadFactor_rsp() {
        return (float)count / (float)capacity;
    }

    void insert_rsp(const Student& s_rsp) {
        if (loadFactor_rsp() > 0.7f) {
            rehash_rsp();
        }

        int key_rsp = s_rsp.roll;
        int h1_rsp = primaryHash_rsp(key_rsp);
        int h2_rsp = secondaryHash_rsp(key_rsp);

        int idx_rsp = -1;
        int firstDeleted_rsp = -1;

        for (int i = 0; i < capacity; ++i) {
            int probe_rsp = (h1_rsp + i * h2_rsp) % capacity;

            if (status[probe_rsp] == 0) { 
                if (firstDeleted_rsp != -1)
                    idx_rsp = firstDeleted_rsp;
                else
                    idx_rsp = probe_rsp;
                break;
            } else if (status[probe_rsp] == 2) { 
                if (firstDeleted_rsp == -1)
                    firstDeleted_rsp = probe_rsp;
            } else if (status[probe_rsp] == 1) { 
                if (table[probe_rsp].roll == key_rsp) {
                    table[probe_rsp] = s_rsp;
                    return;
                }
            }
        }

        if (idx_rsp == -1 && firstDeleted_rsp != -1)
            idx_rsp = firstDeleted_rsp;

        if (idx_rsp == -1) {
            cout << "Insert failed: table full\n";
            return;
        }

        table[idx_rsp] = s_rsp;
        status[idx_rsp] = 1;
        count++;
    }

    Student* search_rsp(int roll_rsp) {
        int h1_rsp = primaryHash_rsp(roll_rsp);
        int h2_rsp = secondaryHash_rsp(roll_rsp);

        for (int i = 0; i < capacity; ++i) {
            int probe_rsp = (h1_rsp + i * h2_rsp) % capacity;
            if (status[probe_rsp] == 0)
                return nullptr;
            if (status[probe_rsp] == 1 && table[probe_rsp].roll == roll_rsp)
                return &table[probe_rsp];
        }
        return nullptr;
    }

    void delete_rsp(int roll_rsp) {
        int h1_rsp = primaryHash_rsp(roll_rsp);
        int h2_rsp = secondaryHash_rsp(roll_rsp);

        for (int i = 0; i < capacity; ++i) {
            int probe_rsp = (h1_rsp + i * h2_rsp) % capacity;
            if (status[probe_rsp] == 0) {
                cout << "Record not found to delete.\n";
                return;
            }
            if (status[probe_rsp] == 1 && table[probe_rsp].roll == roll_rsp) {
                status[probe_rsp] = 2;
                count--;
                cout << "Record with roll " << roll_rsp << " deleted.\n";
                return;
            }
        }
        cout << "Record not found to delete.\n";
    }

    void displayAll_rsp() {
        cout << "\nIndex\tRoll\tName\t\tBranch\tCGPA\tCompany\n";
        cout << "---------------------------------------------------------------\n";
        for (int i = 0; i < capacity; ++i) {
            if (status[i] == 1) {
                cout << i << "\t"
                     << table[i].roll << "\t"
                     << table[i].name << "\t"
                     << table[i].branch << "\t"
                     << table[i].cgpa << "\t"
                     << table[i].company << "\n";
            }
        }
        cout << "\nTable capacity: " << capacity << ", Records: " << count
             << ", Load factor: " << loadFactor_rsp() << "\n";
    }
};

int main() {
    HashTable ht_rsp(11);

    Student s1_rsp = {20101, "ABC", "CSE", 9.1f, "OpenAI"};
    Student s2_rsp = {20102, "PQR", "IT", 8.6f, "Microsoft"};
    Student s3_rsp = {20111, "LMN", "CSE", 8.9f, "Google"};
    Student s4_rsp = {20121, "XYZ", "ECE", 8.2f, "Amazon"};
    Student s5_rsp = {20201, "Eve", "ME", 7.9f, "Infosys"};

    ht_rsp.insert_rsp(s1_rsp);
    ht_rsp.insert_rsp(s2_rsp);
    ht_rsp.insert_rsp(s3_rsp);
    ht_rsp.insert_rsp(s4_rsp);
    ht_rsp.insert_rsp(s5_rsp);

    ht_rsp.displayAll_rsp();

    int key_rsp;
    cout << "\nEnter roll number to search: ";
    cin >> key_rsp;
    Student* found_rsp = ht_rsp.search_rsp(key_rsp);
    if (found_rsp) {
        cout << "\nFound:\n";
        cout << "Roll: " << found_rsp->roll << "\nName: " << found_rsp->name
             << "\nBranch: " << found_rsp->branch << "\nCGPA: " << found_rsp->cgpa
             << "\nCompany: " << found_rsp->company << "\n";
    } else {
        cout << "\nStudent with roll " << key_rsp << " not found.\n";
    }

    cout << "\nEnter roll number to delete: ";
    cin >> key_rsp;
    ht_rsp.delete_rsp(key_rsp);

    ht_rsp.displayAll_rsp();

    return 0;
}

```
## Sample Output  

Index   Roll    Name            Branch  CGPA    Company  
---------------------------------------------------------------  
2       20121   XYZ             ECE     8.2     Amazon  
3       20111   LMN             CSE     8.9     Google  
4       20101   ABC             CSE     9.1     OpenAI  
5       20102   PQR             IT      8.6     Microsoft  
7       20201   Eve             ME      7.9     Infosys  

Table capacity: 11, Records: 5, Load factor: 0.454545  

Enter roll number to search: 20102  

Found:  
Roll: 20102  
Name: PQR  
Branch: IT  
CGPA: 8.6  
Company: Microsoft  

Enter roll number to delete: 20201  
Record with roll 20201 deleted.  

Index   Roll    Name            Branch  CGPA    Company  
---------------------------------------------------------------  
2       20121   XYZ             ECE     8.2     Amazon  
3       20111   LMN             CSE     8.9     Google  
4       20101   ABC             CSE     9.1     OpenAI  
5       20102   PQR             IT      8.6     Microsoft  

Table capacity: 11, Records: 4, Load factor: 0.363636  


## Observation

Using double hashing with dynamic resizing keeps probe lengths short and collisions rare; the portal maintains high performance as records grow while supporting updates and deletions via tombstones (deleted markers), making it suitable for a scalable placement management system.