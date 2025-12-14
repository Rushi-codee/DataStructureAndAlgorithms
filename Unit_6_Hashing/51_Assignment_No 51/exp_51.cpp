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
