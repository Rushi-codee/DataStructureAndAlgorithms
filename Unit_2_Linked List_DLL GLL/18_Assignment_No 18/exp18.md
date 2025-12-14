# Assignment 18: Bubble Sort using Doubly Linked List  

---

## Title  
Implementation of Bubble Sort using Doubly Linked List in C++

---

## Aim  
To design and implement a C++ program that performs Bubble Sort on a list of elements stored in a Doubly Linked List, demonstrating the use of pointer-based traversal and in-place data swapping to sort data dynamically.

---

## Theory  

A Doubly Linked List (DLL) is a linear data structure where each node contains three components:  
1. Data field – stores the actual value of the node.  
2. Pointer to next node – establishes a forward link.  
3. Pointer to previous node – establishes a backward link.  

Unlike a singly linked list, the doubly linked list allows traversal in both directions — forward and backward — making it highly efficient for insertion, deletion, and traversal operations. It provides flexibility in dynamic memory management since nodes can be easily allocated and deallocated at runtime.

The Bubble Sort algorithm works by repeatedly traversing the list and comparing adjacent elements. If two adjacent elements are in the wrong order, their data values are swapped. This process is repeated until no swaps are required, meaning the list is fully sorted. The algorithm “bubbles up” the largest element to the end in each pass.

### Key Points:
- Bubble Sort performs well on small datasets and nearly sorted lists.  
- It requires O(n²) time complexity in the worst case, and O(n) in the best case (when already sorted).  
- For linked lists, only data fields are swapped, not the links, simplifying the implementation.  
- The use of a doubly linked structure makes the traversal more intuitive and flexible compared to singly linked lists.  

This program integrates fundamental data structure concepts (dynamic memory, node linkage, traversal) with a classic sorting algorithm, reinforcing understanding of pointer manipulation and algorithmic logic in C++.

---

## Algorithm  

1. Start the program.  
2. Define a `Node` class containing `data`, `prev`, and `next` pointers.  
3. Define a `DoublyLinkedList` class to manage operations:  
   - `insertEnd_rsp()` → Insert nodes at the end.  
   - `display_rsp()` → Display all nodes.  
   - `bubbleSort_rsp()` → Sort nodes using Bubble Sort.  
4. In `bubbleSort_rsp()`, traverse the list and compare each node’s data with its next node’s data.  
5. Swap their data if they are in the wrong order.  
6. Repeat the process until no swaps occur in a full traversal.  
7. Display the sorted list.  
8. Stop the program.  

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
```
## Sample Output 

Enter number of elements: 5
Enter element 1: 20
Enter element 2: 99
Enter element 3: 1
Enter element 4: 33
Enter element 5: 24

Original List: 20 99 1 33 24 
Sorted List (Ascending Order): 1 20 24 33 99


## Observation

The program successfully demonstrates Bubble Sort on a Doubly Linked List using dynamic node creation and bidirectional traversal. Each pass compares adjacent node data values and swaps them until the list is fully sorted. The results verify that the implementation maintains node link integrity while efficiently sorting the list in ascending order, fulfilling all objectives of the assignment.