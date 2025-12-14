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