# Assignment 16: Implementation of Set using Generalized Linked List  

---

## Title  
Implementation of Set using Generalized Linked List in C++  

---

## Aim  
To write a C++ program that implements a **Set** using a **Generalized Linked List (GLL)** and displays the elements in correct set notation format.

---

## Theory  

A Generalized Linked List (GLL) is an advanced form of linked list in which each node can store either an atom (data element) or another sublist.  
This structure provides flexibility for representing hierarchical or nested data, such as sets within sets.  

Each node in a GLL typically has two pointers:  
1. **Data/Down pointer:** Points to the sublist or atomic data.  
2. **Next pointer:** Points to the next element at the same level.  

For example, a set such as  
`S = { p, q, { r, s, t, {}, {u, v}, w, x, {y, z}, a1, b1 } }`  
can be represented as a combination of lists and sublists.  

By recursively traversing the structure, we can print the elements in correct set notation `{}` form.  
GLLs are widely used in symbolic data processing, compilers, and artificial intelligence to represent complex, nested data structures dynamically.  

This program demonstrates the concept of recursion, pointer manipulation, and hierarchical data representation using a generalized linked list.

---

## Algorithm  

1. **Start**  
2. Define a structure `Node_rsp` having:  
   - `flag` (0 for data, 1 for sublist)  
   - `data` (for atomic value)  
   - `down` (pointer to sublist)  
   - `next` (pointer to next node)  
3. Create a recursive function `createSet_rsp()` to input data:  
   - For each element, ask if it is an atom or sublist.  
   - If atom → create node with data.  
   - If sublist → recursively call `createSet_rsp()`.  
4. Create a recursive function `displaySet_rsp()` to print the structure in `{}` notation.  
5. In `main()`, create the root of the list and call the functions to input and display the set.  
6. **Stop**  

---

## Code  

```cpp
#include <iostream>
#include <string>
using namespace std;

class Node_rsp {
public:
    int flag;               
    string data_rsp;
    Node_rsp* down;
    Node_rsp* next;

    Node_rsp() {
        flag = 0;
        data_rsp = "";
        down = nullptr;
        next = nullptr;
    }
};

class GLL_rsp {
public:
    Node_rsp* head;

    GLL_rsp() {
        head = nullptr;
    }

    Node_rsp* createSet_rsp() {
        Node_rsp* start = nullptr;
        Node_rsp* curr = nullptr;
        string choice;

        cout << "Enter elements (type 'end' to finish this level):\n";

        while (true) {
            cout << "Enter 'a' for atom, 's' for sublist, or 'end' to stop: ";
            cin >> choice;

            if (choice == "end")
                break;

            Node_rsp* newNode = new Node_rsp();

            if (choice == "a") {
                cout << "Enter atom value: ";
                cin >> newNode->data_rsp;
                newNode->flag = 0;
            } else if (choice == "s") {
                cout << "Creating sublist:\n";
                newNode->flag = 1;
                newNode->down = createSet_rsp();
            } else {
                cout << "Invalid choice! Try again.\n";
                delete newNode;
                continue;
            }

            if (start == nullptr) {
                start = newNode;
                curr = newNode;
            } else {
                curr->next = newNode;
                curr = newNode;
            }
        }
        return start;
    }

    void displaySet_rsp(Node_rsp* node) {
        cout << "{ ";
        while (node != nullptr) {
            if (node->flag == 0) {
                cout << node->data_rsp;
            } else {
                displaySet_rsp(node->down);
            }
            if (node->next != nullptr)
                cout << ", ";
            node = node->next;
        }
        cout << " }";
    }
};

int main() {
    GLL_rsp gll_rsp;
    cout << "Create the Generalized Linked List Representation of Set:\n";
    gll_rsp.head = gll_rsp.createSet_rsp();

    cout << "\nSet Representation:\n";
    gll_rsp.displaySet_rsp(gll_rsp.head);
    cout << endl;

    return 0;
}

```
## Sample Output

Create the Generalized Linked List Representation of Set:

Enter elements (type 'end' to finish this level):  
Enter 'a' for atom, 's' for sublist, or 'end' to stop: a  
Enter atom value: 5  
Enter 'a' for atom, 's' for sublist, or 'end' to stop: a  
Enter atom value: 10  
Enter 'a' for atom, 's' for sublist, or 'end' to stop: a  
Enter atom value: 15  
Enter 'a' for atom, 's' for sublist, or 'end' to stop: s  

Creating sublist: 
Enter elements (type 'end' to finish this level):  
Enter 'a' for atom, 's' for sublist, or 'end' to stop: a  
Enter atom value: 1  
Enter 'a' for atom, 's' for sublist, or 'end' to stop: a  
Enter atom value: 2  
Enter 'a' for atom, 's' for sublist, or 'end' to stop: s  

Creating sublist:
Enter elements (type 'end' to finish this level):  
Enter 'a' for atom, 's' for sublist, or 'end' to stop: a  
Enter atom value: 3  
Enter 'a' for atom, 's' for sublist, or 'end' to stop: end  

Enter 'a' for atom, 's' for sublist, or 'end' to stop: end  
Enter 'a' for atom, 's' for sublist, or 'end' to stop: a  
Enter atom value: 20  
Enter 'a' for atom, 's' for sublist, or 'end' to stop: end  

---

Set Representation

{ 5, 10, 15, { 1, 2, { 3 } }, 20 }

## Observation 

The program successfully implements a set using a generalized linked list (GLL). Each node in the list represents either an atomic element or a sublist, allowing the representation of nested sets. The recursive creation and display functions correctly build and print the structure in proper set notation using curly braces. The implementation demonstrates the use of dynamic memory allocation, recursion, and pointer manipulation to handle hierarchical data structures efficiently in C++.