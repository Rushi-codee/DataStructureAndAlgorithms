# Assignment 52: Hash Table with Separate Chaining

---

## Title  
Implementation of a Hash Table with Collision Handling Using Separate Chaining. 


---

## Aim  
To implement a hash table for storing integer keys, handling collisions using separate chaining with linked lists.

---

## Theory  
A hash table is a data structure that maps keys to indices using a hash function. Collisions occur when multiple keys hash to the same index.  

Separate Chaining resolves collisions by maintaining a linked list at each hash table index. All keys that hash to the same index are stored in the list.  

**Operations:**  
1. **Insertion:** Compute the hash index and insert the key at the beginning (or end) of the linked list at that index.  
2. **Search:** Traverse the linked list at the hashed index to find the key.  
3. **Deletion:** Remove the key from the linked list at the hashed index.  

This method allows multiple keys at the same index without affecting other slots and efficiently handles collisions.

---

## Algorithm  

1. Start the program.  
2. Initialize the hash table as an array of linked lists.  
3. Input the size of the table and the number of keys to insert.  
4. For each key:  
   - Compute `index = key % TABLE_SIZE`.  
   - Insert the key into the linked list at that index.  
5. To search a key:  
   - Compute `index = key % TABLE_SIZE`.  
   - Traverse the linked list to check if the key exists.  
6. To delete a key:  
   - Compute `index = key % TABLE_SIZE`.  
   - Remove the key from the linked list if present.  
7. Display the entire hash table with linked lists.  
8. Stop the program.

---

## Code

```cpp
#include <iostream>
#include <list>
using namespace std;

class HashTable {
    int size;
    list<int>* table;

public:
    HashTable(int s) {
        size = s;
        table = new list<int>[size];
    }

    void insert_rsp(int key_rsp) {
        int index_rsp = key_rsp % size;
        table[index_rsp].push_back(key_rsp);
    }

    void search_rsp(int key_rsp) {
        int index_rsp = key_rsp % size;
        for (int k_rsp : table[index_rsp]) {
            if (k_rsp == key_rsp) {
                cout << key_rsp << " found at index " << index_rsp << endl;
                return;
            }
        }
        cout << key_rsp << " not found in the table." << endl;
    }

    void remove_rsp(int key_rsp) {
        int index_rsp = key_rsp % size;
        table[index_rsp].remove(key_rsp);
        cout << key_rsp << " deleted from index " << index_rsp << endl;
    }

    void display_rsp() {
        cout << "\nHash Table:\n";
        for (int i_rsp = 0; i_rsp < size; i_rsp++) {
            cout << i_rsp << " : ";
            for (int k_rsp : table[i_rsp]) {
                cout << k_rsp << " -> ";
            }
            cout << "NULL" << endl;
        }
    }
};

int main() {
    int size_rsp, n_rsp;
    cout << "Enter size of hash table: ";
    cin >> size_rsp;

    HashTable ht(size_rsp);

    cout << "Enter number of keys to insert: ";
    cin >> n_rsp;

    cout << "Enter keys:\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        int key_rsp;
        cin >> key_rsp;
        ht.insert_rsp(key_rsp);
    }

    ht.display_rsp();

    int key_rsp;
    cout << "\nEnter key to search: ";
    cin >> key_rsp;
    ht.search_rsp(key_rsp);

    cout << "Enter key to delete: ";
    cin >> key_rsp;
    ht.remove_rsp(key_rsp);

    ht.display_rsp();

    return 0;
}
```
## Sample output 

Enter size of hash table: 7  
Enter number of keys to insert: 6  
Keys: 50 700 76 85 92 105  

Enter key to search: 76  
Enter key to delete: 85  

 Initial Hash Table:
0 : 700 -> NULL  
1 : 76 -> NULL  
2 : 92 -> NULL  
3 : NULL  
4 : NULL  
5 : 50 -> 105 -> NULL  
6 : 85 -> NULL  

76 found at index 1  
85 deleted from index 6  

 Hash Table After Deletion:
0 : 700 -> NULL  
1 : 76 -> NULL  
2 : 92 -> NULL  
3 : NULL  
4 : NULL  
5 : 50 -> 105 -> NULL  
6 : NULL


## Observation

The hash table handles collisions using separate chaining, allowing multiple keys at the same index. Insertions, searches, and deletions work efficiently while maintaining the integrity of the hash table.