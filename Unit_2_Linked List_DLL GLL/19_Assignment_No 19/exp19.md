# Assignment 19: Doubly Linked List – Insertion and Deletion Operations  

---

## Title  
Implementation of Insertion and Deletion Operations on a Doubly Linked List in C++  

---

## Aim  
To write a C++ program that creates a **Doubly Linked List (DLL)** and performs **insertion and deletion operations** in all possible cases.  

---

## Theory  
A Doubly Linked List (DLL) is a type of linked list in which each node contains three parts —  
1. **Data** (stores the value),  
2. **Pointer to the previous node (prev)**, and  
3. **Pointer to the next node (next)**.  

This structure allows traversal in both forward and backward directions, unlike a singly linked list.  
It provides flexibility in insertion and deletion operations because nodes can be efficiently added or removed without shifting elements as in arrays.  

Insertion can occur at:
- The **beginning**,  
- The **end**, or  
- A **specific position** within the list.  

Similarly, deletion can be performed at any of these positions.  
By properly updating the `prev` and `next` pointers of neighboring nodes, the integrity of the list is maintained even after modifications.  

This assignment demonstrates dynamic memory management, bidirectional traversal, and manipulation of node links in C++.

---

## Algorithm  

1. Start the program.  
2. Define a `Node` class with members `data`, `prev`, and `next`.  
3. Create a `DoublyLinkedList` class with a `head` pointer and the following functions:  
   - `insertAtBeginning()`  
   - `insertAtEnd()`  
   - `insertAtPosition()`  
   - `deleteAtBeginning()`  
   - `deleteAtEnd()`  
   - `deleteAtPosition()`  
   - `display()`  
4. Perform user-selected operations using a menu-driven approach.  
5. Stop the program.  

---

## Code  

```cpp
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

```
## Sample Output 

 === Doubly Linked List Menu ===
1. Insert at Beginning  
2. Insert at End  
3. Insert at Position  
4. Delete at Beginning  
5. Delete at End  
6. Delete at Position  
7. Display  
8. Exit  


Enter your choice: 1  
Enter value: 10  

Enter your choice: 1  
Enter value: 20  

Display:
List: 20 10  

Enter your choice: 2  
Enter value: 40  

Display: 
List: 20 10 40  


Enter your choice: 3  
Enter position: 2  
Enter value: 5  

Display:  
List: 20 5 10 40  


Enter your choice: 4  

Display:
List: 5 10 40  

Enter your choice: 5  

Display:  
List: 5 10  

Enter your choice: 6  
Enter position: 2  

Display:  
List: 5  

Enter your choice: 8  
Output: Exiting...

## Observation

The program successfully creates and manages a Doubly Linked List, performing insertion and deletion operations at various positions. The results confirm correct bidirectional linking, proper pointer adjustments, and efficient node manipulation in C++.