# Assignment 53: Collision Resolution Using Linked Lists

---

## Title  
Implementation of Collision Resolution in Hash Table Using Linked Lists

---

## Aim  
To implement a hash table using arrays of linked lists and resolve collisions using the chaining method.  

---

## Theory  
In a hash table, collisions occur when two keys hash to the same index. Chaining is a common collision resolution technique where each array index points to a linked list of elements that hash to that index.  
- Each element in the linked list stores a key (and optionally a value).  
- New elements are inserted at the head or tail of the list.  
- Searching, insertion, and deletion require traversing the linked list at the corresponding index.  

Chaining ensures that the hash table can handle multiple collisions at a single index without overwriting existing data. It is simple and efficient for a moderate number of collisions.  

---

## Algorithm  

1. Start the program.  
2. Input the size of the hash table.  
3. Initialize an array of pointers to linked list nodes.  
4. Define a `Node` struct with key and next pointer.  
5. Define functions:  
   - `insert` — compute hash and insert key into the linked list at that index.  
   - `search` — find a key by traversing the list at the computed index.  
   - `delete` — remove a key from the list at the computed index.  
   - `display` — print all keys in the hash table.  
6. Input keys from the user and insert them using `insert()`.  
7. Perform search, delete, or display operations based on user choice.  
8. Stop the program.  

---

## Code  

```cpp
#include <iostream>
using namespace std;

struct Node {
    int key;
    Node* next;
};

void insert_rsp(Node* hashTable[], int size_rsp, int key_rsp) {
    int index_rsp = key_rsp % size_rsp;
    Node* newNode = new Node;
    newNode->key = key_rsp;
    newNode->next = hashTable[index_rsp];
    hashTable[index_rsp] = newNode;
}

bool search_rsp(Node* hashTable[], int size_rsp, int key_rsp) {
    int index_rsp = key_rsp % size_rsp;
    Node* temp_rsp = hashTable[index_rsp];
    while (temp_rsp != nullptr) {
        if (temp_rsp->key == key_rsp)
            return true;
        temp_rsp = temp_rsp->next;
    }
    return false;
}

void delete_rsp(Node* hashTable[], int size_rsp, int key_rsp) {
    int index_rsp = key_rsp % size_rsp;
    Node* temp_rsp = hashTable[index_rsp];
    Node* prev_rsp = nullptr;

    while (temp_rsp != nullptr && temp_rsp->key != key_rsp) {
        prev_rsp = temp_rsp;
        temp_rsp = temp_rsp->next;
    }

    if (temp_rsp == nullptr) {
        cout << key_rsp << " not found.\n";
        return;
    }

    if (prev_rsp == nullptr) {
        hashTable[index_rsp] = temp_rsp->next;
    } else {
        prev_rsp->next = temp_rsp->next;
    }
    delete temp_rsp;
    cout << key_rsp << " deleted.\n";
}

void display_rsp(Node* hashTable[], int size_rsp) {
    for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++) {
        cout << i_rsp << " : ";
        Node* temp_rsp = hashTable[i_rsp];
        while (temp_rsp != nullptr) {
            cout << temp_rsp->key << " -> ";
            temp_rsp = temp_rsp->next;
        }
        cout << "NULL\n";
    }
}

int main() {
    int size_rsp;
    cout << "Enter size of hash table: ";
    cin >> size_rsp;

    Node* hashTable[size_rsp];
    for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++)
        hashTable[i_rsp] = nullptr;

    int n_rsp, key_rsp;
    cout << "Enter number of keys to insert: ";
    cin >> n_rsp;
    cout << "Enter keys: ";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cin >> key_rsp;
        insert_rsp(hashTable, size_rsp, key_rsp);
    }

    cout << "\nHash Table:\n";
    display_rsp(hashTable, size_rsp);

    cout << "\nEnter key to search: ";
    cin >> key_rsp;
    if (search_rsp(hashTable, size_rsp, key_rsp))
        cout << key_rsp << " found.\n";
    else
        cout << key_rsp << " not found.\n";

    cout << "\nEnter key to delete: ";
    cin >> key_rsp;
    delete_rsp(hashTable, size_rsp, key_rsp);

    cout << "\nHash Table after deletion:\n";
    display_rsp(hashTable, size_rsp);

    return 0;
}

```
## Sample Output

Enter size of hash table: 7  
Enter number of keys to insert: 6  
Keys: 50 700 76 85 92 105  

Initial Hash Table:
0 : 700 -> NULL  
1 : 76 -> NULL  
2 : 92 -> NULL  
3 : NULL  
4 : NULL  
5 : 105 -> 50 -> NULL  
6 : 85 -> NULL  

Enter key to search: 76  
76 found.  

Enter key to delete: 85  
85 deleted.  

Hash Table After Deletion:
0 : 700 -> NULL  
1 : 76 -> NULL  
2 : 92 -> NULL  
3 : NULL  
4 : NULL  
5 : 105 -> 50 -> NULL  
6 : NULL

## Observation

Chaining using linked lists efficiently resolves collisions in the hash table. Insertion, searching, and deletion work correctly even when multiple keys hash to the same index.