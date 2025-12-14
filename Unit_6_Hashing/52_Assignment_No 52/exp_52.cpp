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


