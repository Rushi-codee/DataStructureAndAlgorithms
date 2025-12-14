# Assignment 20: Front and Back Split of a Linked List  

---

## Title  
Implementation of Front and Back Split Operation on a Singly Linked List in C++  

---

## Aim  
To write a C++ program that splits a singly linked list into two sublists — a front half and a back half. If the list has an odd number of elements, the extra element should be part of the front list.  

---

## Theory  
A singly linked list is a dynamic data structure where each node contains data and a pointer to the next node. The FrontBackSplit operation divides the list into two halves efficiently using the Tortoise and Hare algorithm. The slow pointer moves one step at a time, and the fast pointer moves two steps. When the fast pointer reaches the end, the slow pointer marks the midpoint. The front list contains one more node if the list length is odd. This method works in O(n) time and O(1) space, making it efficient for all list sizes.  

---

## Algorithm  
1. Start the program.  
2. Define a `Node_rsp` structure with `data_rsp` and `next_rsp` pointer.  
3. Create a singly linked list with `insert_rsp()` and `display_rsp()` functions.  
4. Implement `frontBackSplit_rsp()` using the Tortoise and Hare pointer logic.  
5. Handle cases for empty and single-node lists.  
6. Split the list into two halves and disconnect them properly.  
7. Display both the front and back lists.  
8. Stop the program.  

---

## Code  

```cpp
#include <iostream>
using namespace std;

class Node_rsp {
public:
    int data_rsp;
    Node_rsp* next_rsp;
    Node_rsp(int data_rsp) {
        this->data_rsp = data_rsp;
        next_rsp = nullptr;
    }
};

class LinkedList_rsp {
public:
    Node_rsp* head_rsp;
    LinkedList_rsp() { head_rsp = nullptr; }

    // Insert node at end
    void insert_rsp(int data_rsp) {
        Node_rsp* newNode_rsp = new Node_rsp(data_rsp);
        if (!head_rsp) {
            head_rsp = newNode_rsp;
            return;
        }
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp->next_rsp)
            temp_rsp = temp_rsp->next_rsp;
        temp_rsp->next_rsp = newNode_rsp;
    }

    // Display list
    void display_rsp(Node_rsp* node_rsp) {
        while (node_rsp) {
            cout << node_rsp->data_rsp << " ";
            node_rsp = node_rsp->next_rsp;
        }
        cout << endl;
    }

    // Front and Back Split function
    void frontBackSplit_rsp(Node_rsp* source_rsp, Node_rsp** front_rsp, Node_rsp** back_rsp) {
        if (source_rsp == nullptr || source_rsp->next_rsp == nullptr) {
            *front_rsp = source_rsp;
            *back_rsp = nullptr;
            return;
        }

        Node_rsp* slow_rsp = source_rsp;
        Node_rsp* fast_rsp = source_rsp->next_rsp;

        // Move fast by 2 and slow by 1
        while (fast_rsp != nullptr) {
            fast_rsp = fast_rsp->next_rsp;
            if (fast_rsp != nullptr) {
                slow_rsp = slow_rsp->next_rsp;
                fast_rsp = fast_rsp->next_rsp;
            }
        }

        // Split the list
        *front_rsp = source_rsp;
        *back_rsp = slow_rsp->next_rsp;
        slow_rsp->next_rsp = nullptr;
    }
};

int main() {
    LinkedList_rsp list_rsp;
    int n_rsp, val_rsp;

    cout << "Enter number of elements: ";
    cin >> n_rsp;

    cout << "Enter elements: ";
    for (int i = 0; i < n_rsp; i++) {
        cin >> val_rsp;
        list_rsp.insert_rsp(val_rsp);
    }

    Node_rsp* front_rsp = nullptr;
    Node_rsp* back_rsp = nullptr;

    list_rsp.frontBackSplit_rsp(list_rsp.head_rsp, &front_rsp, &back_rsp);

    cout << "\nFront List: ";
    list_rsp.display_rsp(front_rsp);

    cout << "Back List: ";
    list_rsp.display_rsp(back_rsp);

    return 0;
}

```

## Sample Output 

Enter number of elements: 5  
Enter elements: 
10  
20  
30  
40  
50  

Front List:  
10 20 30  
Back List:  
40 50

## Observation

The program efficiently divides a singly linked list into two halves using the Tortoise and Hare pointer technique. It correctly handles both even and odd-length lists, ensuring that the front list receives the extra node when required. This implementation demonstrates the use of pointer manipulation, traversal, and dynamic memory management in C++ for linked list operations.