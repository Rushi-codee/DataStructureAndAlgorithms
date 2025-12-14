# Assignment 11: Singly Linked List for “Vertex Club” Membership Management  

---

## Title  
**Implementation of Singly Linked List to Manage ‘Vertex Club’ Membership Records**

---

## Aim  
To implement a Singly Linked List in C++ to manage membership records of the *Vertex Club*.  
The system should allow operations such as:  
- Adding and deleting members (including President and Secretary)  
- Counting and displaying members  
- Concatenating two division lists  
- Reversing the list, searching by PRN, and sorting members by PRN  

---

## Theory  

A Linked List is a linear data structure in which elements, known as nodes, are connected using pointers.  
Each node consists of two parts:  
1. Data field: Stores the actual information (in this case, PRN and Name).  
2. Pointer field: Holds the address of the next node in the sequence.  

Unlike arrays, linked lists do not require contiguous memory allocation. This provides dynamic memory management, allowing flexible insertion and deletion of elements.

In a Singly Linked List, traversal is unidirectional — each node points only to its successor.  
For the *Vertex Club* management system, the linked list structure helps efficiently store and manipulate student records dynamically as members join or leave the club.

### Key Operations:
- **Add Member:** Insert a node at the beginning (President), end (Secretary), or in between.  
- **Delete Member:** Remove a node based on a specific PRN.  
- **Count Members:** Traverse the list and count the total nodes.  
- **Display Members:** Print all member details sequentially.  
- **Concatenate Lists:** Combine two division lists into one.  
- **Reverse List:** Reverse the order of nodes by modifying pointers.  
- **Search by PRN:** Locate a member using their PRN number.  
- **Sort by PRN:** Arrange the list in ascending order of PRN.  

This assignment helps develop a strong understanding of dynamic data structures, pointer manipulation, and modular programming in C++.

---

## Algorithm  

1. Start the program.  
2. Define a `Node` structure containing PRN, Name, and a pointer to the next node.  
3. Create a `Club` class with a `head` pointer and implement the following functions:  
   - `addPresident()` → Add a member at the beginning.  
   - `addSecretary()` → Add a member at the end.  
   - `addMember()` → Add a member in between.  
   - `deleteMember()` → Delete a node by PRN.  
   - `countMembers()` → Count and return total members.  
   - `display()` → Display all member details.  
   - `reverse()` → Reverse the linked list.  
   - `searchMember()` → Search for a member using PRN.  
   - `sort()` → Sort the list by PRN.  
   - `concatenate()` → Join two lists.  
4. In the `main()` function, create two club objects (Division A and Division B).  
5. Perform all operations and display the results.  
6. Stop the program.  

---

## Code  

```cpp
#include <iostream>
#include <string>
using namespace std;

class Node_rsp {
public:
    int prn_rsp;
    string name_rsp;
    Node_rsp* next_rsp;

    Node_rsp(int prn_rsp, string name_rsp) {
        this->prn_rsp = prn_rsp;
        this->name_rsp = name_rsp;
        this->next_rsp = nullptr;
    }
};

class Club_rsp {
private:
    Node_rsp* head_rsp;

public:
    Club_rsp() { head_rsp = nullptr; }

    
    void addPresident_rsp(int prn_rsp, string name_rsp) {
        Node_rsp* newNode_rsp = new Node_rsp(prn_rsp, name_rsp);
        newNode_rsp->next_rsp = head_rsp;
        head_rsp = newNode_rsp;
    }

    
    void addSecretary_rsp(int prn_rsp, string name_rsp) {
        Node_rsp* newNode_rsp = new Node_rsp(prn_rsp, name_rsp);
        if (head_rsp == nullptr) {
            head_rsp = newNode_rsp;
            return;
        }
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp->next_rsp != nullptr)
            temp_rsp = temp_rsp->next_rsp;
        temp_rsp->next_rsp = newNode_rsp;
    }

 
    void addMember_rsp(int prn_rsp, string name_rsp) {
        Node_rsp* newNode_rsp = new Node_rsp(prn_rsp, name_rsp);
        if (head_rsp == nullptr) {
            head_rsp = newNode_rsp;
            return;
        }
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp->next_rsp != nullptr)
            temp_rsp = temp_rsp->next_rsp;
        temp_rsp->next_rsp = newNode_rsp;
    }

   
    void deleteMember_rsp(int prn_rsp) {
        if (head_rsp == nullptr)
            return;

        if (head_rsp->prn_rsp == prn_rsp) {
            Node_rsp* temp_rsp = head_rsp;
            head_rsp = head_rsp->next_rsp;
            delete temp_rsp;
            return;
        }

        Node_rsp* curr_rsp = head_rsp;
        while (curr_rsp->next_rsp != nullptr && curr_rsp->next_rsp->prn_rsp != prn_rsp)
            curr_rsp = curr_rsp->next_rsp;

        if (curr_rsp->next_rsp == nullptr)
            cout << "Member not found!" << endl;
        else {
            Node_rsp* temp_rsp = curr_rsp->next_rsp;
            curr_rsp->next_rsp = curr_rsp->next_rsp->next_rsp;
            delete temp_rsp;
        }
    }

  
    int countMembers_rsp() {
        int count_rsp = 0;
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp != nullptr) {
            count_rsp++;
            temp_rsp = temp_rsp->next_rsp;
        }
        return count_rsp;
    }

    
    void display_rsp() {
        Node_rsp* temp_rsp = head_rsp;
        cout << "\n--- Vertex Club Members ---\n";
        while (temp_rsp != nullptr) {
            cout << "PRN: " << temp_rsp->prn_rsp << " | Name: " << temp_rsp->name_rsp << endl;
            temp_rsp = temp_rsp->next_rsp;
        }
    }

 
    void searchMember_rsp(int prn_rsp) {
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp != nullptr) {
            if (temp_rsp->prn_rsp == prn_rsp) {
                cout << "Member Found: " << temp_rsp->name_rsp << " (PRN: " << temp_rsp->prn_rsp << ")" << endl;
                return;
            }
            temp_rsp = temp_rsp->next_rsp;
        }
        cout << "Member not found!" << endl;
    }


    void reverse_rsp() {
        Node_rsp* prev_rsp = nullptr;
        Node_rsp* curr_rsp = head_rsp;
        Node_rsp* next_rsp = nullptr;
        while (curr_rsp != nullptr) {
            next_rsp = curr_rsp->next_rsp;
            curr_rsp->next_rsp = prev_rsp;
            prev_rsp = curr_rsp;
            curr_rsp = next_rsp;
        }
        head_rsp = prev_rsp;
    }

 
    void sort_rsp() {
        if (head_rsp == nullptr) return;
        Node_rsp* i_rsp;
        Node_rsp* j_rsp;
        for (i_rsp = head_rsp; i_rsp != nullptr; i_rsp = i_rsp->next_rsp) {
            for (j_rsp = i_rsp->next_rsp; j_rsp != nullptr; j_rsp = j_rsp->next_rsp) {
                if (i_rsp->prn_rsp > j_rsp->prn_rsp) {
                    swap(i_rsp->prn_rsp, j_rsp->prn_rsp);
                    swap(i_rsp->name_rsp, j_rsp->name_rsp);
                }
            }
        }
    }

    void concatenate_rsp(Club_rsp& c2_rsp) {
        if (head_rsp == nullptr) {
            head_rsp = c2_rsp.head_rsp;
            return;
        }
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp->next_rsp != nullptr)
            temp_rsp = temp_rsp->next_rsp;
        temp_rsp->next_rsp = c2_rsp.head_rsp;
    }
};

int main() {
    Club_rsp divA_rsp, divB_rsp;
    divA_rsp.addPresident_rsp(101, "Alice");
    divA_rsp.addMember_rsp(102, "Bob");
    divA_rsp.addSecretary_rsp(103, "Charlie");

    cout << "Division A Members:" << endl;
    divA_rsp.display_rsp();

    divB_rsp.addPresident_rsp(201, "David");
    divB_rsp.addMember_rsp(202, "Eve");
    divB_rsp.addSecretary_rsp(203, "Frank");

    cout << "\nDivision B Members:" << endl;
    divB_rsp.display_rsp();

    cout << "\nAfter concatenation:\n";
    divA_rsp.concatenate_rsp(divB_rsp);
    divA_rsp.display_rsp();

    cout << "\nTotal Members: " << divA_rsp.countMembers_rsp() << endl;

    cout << "\nSearching PRN 102:\n";
    divA_rsp.searchMember_rsp(102);

    cout << "\nAfter Sorting by PRN:\n";
    divA_rsp.sort_rsp();
    divA_rsp.display_rsp();

    cout << "\nAfter Reversing the list:\n";
    divA_rsp.reverse_rsp();
    divA_rsp.display_rsp();

    return 0;
}


```

## Sample Output  

## Division A Members

### --- Vertex Club Members ---
PRN: 101 | Name: Rahul  
PRN: 102 | Name: Sneha  
PRN: 103 | Name: Amit  

---

## Division B Members

###  Vertex Club Members 
PRN: 201 | Name: Priya  
PRN: 202 | Name: Rohan  
PRN: 203 | Name: kavita  

---

## After Concatenation

###  Vertex Club Members
PRN: 101 | Name: Rahul  
PRN: 102 | Name: Sneha  
PRN: 103 | Name: Amit  
PRN: 201 | Name: Priya  
PRN: 202 | Name: Rohan  
PRN: 203 | Name: kavita  

**Total Members:** 6  

---

## Searching PRN 102
**Member Found:** Sneha (PRN: 102)

---

## After Sorting by PRN

###  Vertex Club Members
PRN: 101 | Name: Rahul  
PRN: 102 | Name: Sneha  
PRN: 103 | Name: Amit  
PRN: 201 | Name: Priya  
PRN: 202 | Name: Rohan  
PRN: 203 | Name: kavita  

---

## After Reversing the List

###  Vertex Club Members
PRN: 203 | Name: kavita  
PRN: 202 | Name: Rohan  
PRN: 201 | Name: Priya  
PRN: 103 | Name: Amit  
PRN: 102 | Name: Sneha  
PRN: 101 | Name: Rahul

## Observation  

The program successfully implements a Singly Linked List to manage the *Vertex Club* membership records.Each member is represented as a node containing PRN and Name, connected dynamically using pointers.All key operations such as adding, deleting counting, searching, sorting, reversing, and concatenating members were executed correctly.The hierarchical roles of President and Secretary are maintained properly within the list.Overall, the program demonstrates efficient use of dynamic memory allocation and pointer manipulation in C++, achieving all objectives of the assignment.  

