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
    DoublyLinkedList() { head = nullptr; }

    void insertAtBeginning_rsp(int val_rsp) {
        Node* newNode_rsp = new Node(val_rsp);
        if (!head) {
            head = newNode_rsp;
            return;
        }
        newNode_rsp->next = head;
        head->prev = newNode_rsp;
        head = newNode_rsp;
    }

    void insertAtEnd_rsp(int val_rsp) {
        Node* newNode_rsp = new Node(val_rsp);
        if (!head) {
            head = newNode_rsp;
            return;
        }
        Node* temp_rsp = head;
        while (temp_rsp->next)
            temp_rsp = temp_rsp->next;
        temp_rsp->next = newNode_rsp;
        newNode_rsp->prev = temp_rsp;
    }

    void insertAtPosition_rsp(int pos_rsp, int val_rsp) {
        if (pos_rsp <= 1) {
            insertAtBeginning_rsp(val_rsp);
            return;
        }
        Node* newNode_rsp = new Node(val_rsp);
        Node* temp_rsp = head;

        for (int i_rsp = 1; i_rsp < pos_rsp - 1 && temp_rsp; i_rsp++)
            temp_rsp = temp_rsp->next;

        if (!temp_rsp) {
            cout << "Position out of range!" << endl;
            return;
        }

        newNode_rsp->next = temp_rsp->next;
        newNode_rsp->prev = temp_rsp;
        if (temp_rsp->next)
            temp_rsp->next->prev = newNode_rsp;
        temp_rsp->next = newNode_rsp;
    }

    void deleteAtBeginning_rsp() {
        if (!head) {
            cout << "List is empty!" << endl;
            return;
        }
        Node* temp_rsp = head;
        head = head->next;
        if (head)
            head->prev = nullptr;
        delete temp_rsp;
    }

    void deleteAtEnd_rsp() {
        if (!head) {
            cout << "List is empty!" << endl;
            return;
        }
        Node* temp_rsp = head;
        while (temp_rsp->next)
            temp_rsp = temp_rsp->next;

        if (temp_rsp->prev)
            temp_rsp->prev->next = nullptr;
        else
            head = nullptr;
        delete temp_rsp;
    }

    void deleteAtPosition_rsp(int pos_rsp) {
        if (!head) {
            cout << "List is empty!" << endl;
            return;
        }
        Node* temp_rsp = head;
        for (int i_rsp = 1; temp_rsp && i_rsp < pos_rsp; i_rsp++)
            temp_rsp = temp_rsp->next;

        if (!temp_rsp) {
            cout << "Position out of range!" << endl;
            return;
        }

        if (temp_rsp->prev)
            temp_rsp->prev->next = temp_rsp->next;
        else
            head = temp_rsp->next;

        if (temp_rsp->next)
            temp_rsp->next->prev = temp_rsp->prev;

        delete temp_rsp;
    }

    void display_rsp() {
        Node* temp_rsp = head;
        cout << "List: ";
        while (temp_rsp) {
            cout << temp_rsp->data << " ";
            temp_rsp = temp_rsp->next;
        }
        cout << endl;
    }
};

int main() {
    DoublyLinkedList dll_rsp;
    int choice_rsp, val_rsp, pos_rsp;

    do {
        cout << "\n=== Doubly Linked List Menu ===\n";
        cout << "1. Insert at Beginning\n2. Insert at End\n3. Insert at Position\n";
        cout << "4. Delete at Beginning\n5. Delete at End\n6. Delete at Position\n7. Display\n8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_rsp;

        switch (choice_rsp) {
        case 1:
            cout << "Enter value: ";
            cin >> val_rsp;
            dll_rsp.insertAtBeginning_rsp(val_rsp);
            break;
        case 2:
            cout << "Enter value: ";
            cin >> val_rsp;
            dll_rsp.insertAtEnd_rsp(val_rsp);
            break;
        case 3:
            cout << "Enter position: ";
            cin >> pos_rsp;
            cout << "Enter value: ";
            cin >> val_rsp;
            dll_rsp.insertAtPosition_rsp(pos_rsp, val_rsp);
            break;
        case 4:
            dll_rsp.deleteAtBeginning_rsp();
            break;
        case 5:
            dll_rsp.deleteAtEnd_rsp();
            break;
        case 6:
            cout << "Enter position: ";
            cin >> pos_rsp;
            dll_rsp.deleteAtPosition_rsp(pos_rsp);
            break;
        case 7:
            dll_rsp.display_rsp();
            break;
        case 8:
            cout << "Exiting..." << endl;
            break;
        default:
            cout << "Invalid choice!" << endl;
        }
    } while (choice_rsp != 8);

    return 0;
}
