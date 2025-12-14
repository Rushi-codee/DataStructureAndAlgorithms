# Assignment 51: Hash Table with Linear Probing

---

## Title  
Implementation of a Hash Table with Collision Resolution Using Linear Probing  

---

## Aim  
To implement a hash table for storing integer keys, resolving collisions using linear probing.

---

## Theory  
A hash table is a data structure that maps keys to indices in an array using a hash function. Collisions occur when two keys map to the same index.  

Linear Probing is a collision resolution technique where, if a collision occurs at index `i`, the algorithm checks the next index `(i+1) % TABLE_SIZE`, then `(i+2) % TABLE_SIZE`, and so on, until an empty slot is found.  

**Operations:**  
1. **Insertion:** Place the key at the hashed index or next available slot using linear probing.  
2. **Search:** Check the hashed index and, if not found, search subsequent slots using linear probing.  
3. **Deletion:** Mark the slot as deleted without affecting the probing sequence.

---

## Algorithm  

1. Start the program.  
2. Initialize the hash table with all slots empty (`-1`).  
3. Input the size of the table and the number of keys to insert.  
4. For each key:  
   - Compute `index = key % TABLE_SIZE`.  
   - If the slot is empty, insert the key.  
   - If the slot is occupied, use linear probing to find the next empty slot.  
5. To search a key:  
   - Compute initial index `key % TABLE_SIZE`.  
   - If key not found, probe next slots until found or all slots checked.  
6. To delete a key:  
   - Search for the key.  
   - Mark the slot as deleted (`-2`) if found.  
7. Display the final hash table.  
8. Stop the program.

---

## Code

```cpp
#include <iostream>
using namespace std;

class HashTable{
    int* table_rsp;
    int size_rsp;

public:
    HashTable(int s_rsp) {
        size_rsp = s_rsp;
        table_rsp = new int[size_rsp];
        for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++)
            table_rsp[i_rsp] = -1; 
    }

    void insert_rsp(int key_rsp) {
        int index_rsp = key_rsp % size_rsp;
        int original_index_rsp = index_rsp;
        while (table_rsp[index_rsp] != -1 && table_rsp[index_rsp] != -2) {
            index_rsp = (index_rsp + 1) % size_rsp;
            if (index_rsp == original_index_rsp) {
                cout << "Hash table is full. Cannot insert " << key_rsp << endl;
                return;
            }
        }
        table_rsp[index_rsp] = key_rsp;
    }

    void search_rsp(int key_rsp) {
        int index_rsp = key_rsp % size_rsp;
        int original_index_rsp = index_rsp;
        while (table_rsp[index_rsp] != -1) {
            if (table_rsp[index_rsp] == key_rsp) {
                cout << key_rsp << " found at index " << index_rsp << endl;
                return;
            }
            index_rsp = (index_rsp + 1) % size_rsp;
            if (index_rsp == original_index_rsp) break;
        }
        cout << key_rsp << " not found in the table." << endl;
    }

    void remove_rsp(int key_rsp) {
        int index_rsp = key_rsp % size_rsp;
        int original_index_rsp = index_rsp;
        while (table_rsp[index_rsp] != -1) {
            if (table_rsp[index_rsp] == key_rsp) {
                table_rsp[index_rsp] = -2; 
                cout << key_rsp << " deleted from index " << index_rsp << endl;
                return;
            }
            index_rsp = (index_rsp + 1) % size_rsp;
            if (index_rsp == original_index_rsp) break;
        }
        cout << key_rsp << " not found to delete." << endl;
    }

    void display_rsp() {
        cout << "\nHash Table:\n";
        for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++) {
            cout << i_rsp << " : ";
            if (table_rsp[i_rsp] == -1)
                cout << "Empty";
            else if (table_rsp[i_rsp] == -2)
                cout << "Deleted";
            else
                cout << table_rsp[i_rsp];
            cout << endl;
        }
    }
};

int main() {
    int size_rsp, n_rsp;
    cout << "Enter size of hash table: ";
    cin >> size_rsp;

    HashTable ht_rsp(size_rsp);

    cout << "Enter number of keys to insert: ";
    cin >> n_rsp;

    cout << "Enter keys:\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        int key_rsp;
        cin >> key_rsp;
        ht_rsp.insert_rsp(key_rsp);
    }

    ht_rsp.display_rsp();

    int key_rsp;
    cout << "\nEnter key to search: ";
    cin >> key_rsp;
    ht_rsp.search_rsp(key_rsp);

    cout << "Enter key to delete: ";
    cin >> key_rsp;
    ht_rsp.remove_rsp(key_rsp);

    ht_rsp.display_rsp();

    return 0;
}
```
## Sample Output 

Enter size of hash table: 7  
Enter number of keys to insert: 5  
Enter keys:  
50 700 76 85 92  

 Hash Table:
0 : 700  
1 : 50  
2 : 85  
3 : 92  
4 : Empty  
5 : Empty  
6 : 76  

Enter key to search: 85  
85 found at index 2  

Enter key to delete: 76  
76 deleted from index 6  

Hash Table After Deletion:
0 : 700  
1 : 50  
2 : 85  
3 : 92  
4 : Empty  
5 : Empty  
6 : Deleted

## Observation

The hash table correctly stores keys and resolves collisions using linear probing. Search and deletion operations work as expected, with deleted slots marked distinctly to maintain probe sequences.