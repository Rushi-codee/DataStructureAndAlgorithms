#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* prev;

    Node(int val) {
        data = val;
        next = nullptr;
        prev = nullptr;
    }
};

class DoublyLinkedList {
private:
    Node* head;

public:
    DoublyLinkedList() {
        head = nullptr;
    }

    void insertEnd_rsp(int val_rsp) {
        Node* newNode_rsp = new Node(val_rsp);
        if (head == nullptr) {
            head = newNode_rsp;
            return;
        }

        Node* temp_rsp = head;
        while (temp_rsp->next != nullptr)
            temp_rsp = temp_rsp->next;

        temp_rsp->next = newNode_rsp;
        newNode_rsp->prev = temp_rsp;
    }

    void display_rsp() {
        Node* temp_rsp = head;
        while (temp_rsp != nullptr) {
            cout << temp_rsp->data << " ";
            temp_rsp = temp_rsp->next;
        }
        cout << endl;
    }

    void bubbleSort_rsp() {
        if (head == nullptr)
            return;

        bool swapped_rsp;
        Node* ptr1_rsp;
        Node* lptr_rsp = nullptr;

        do {
            swapped_rsp = false;
            ptr1_rsp = head;

            while (ptr1_rsp->next != lptr_rsp) {
                if (ptr1_rsp->data > ptr1_rsp->next->data) {
                    int temp_rsp = ptr1_rsp->data;
                    ptr1_rsp->data = ptr1_rsp->next->data;
                    ptr1_rsp->next->data = temp_rsp;
                    swapped_rsp = true;
                }
                ptr1_rsp = ptr1_rsp->next;
            }
            lptr_rsp = ptr1_rsp;
        } while (swapped_rsp);
    }
};

int main() {
    DoublyLinkedList list_rsp;
    int n_rsp, val_rsp;

    cout << "Enter number of elements: ";
    cin >> n_rsp;

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << "Enter element " << i_rsp + 1 << ": ";
        cin >> val_rsp;
        list_rsp.insertEnd_rsp(val_rsp);
    }

    cout << "\nOriginal List: ";
    list_rsp.display_rsp();

    list_rsp.bubbleSort_rsp();

    cout << "Sorted List (Ascending Order): ";
    list_rsp.display_rsp();

    return 0;
}
