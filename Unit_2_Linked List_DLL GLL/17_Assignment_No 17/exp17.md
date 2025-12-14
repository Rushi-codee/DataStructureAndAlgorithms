# Assignment 17: Polynomial Addition Using Singly Linked List  

---

## Title  
Implementation of Polynomial Addition Using Singly Linked List in C++  

---

## Aim  
Write a C++ program to represent two polynomials using singly linked lists and perform their addition.

---

## Theory  

A polynomial is an expression consisting of variables and coefficients, combined using addition, subtraction, and multiplication.  
For example:  
P₁(x) = 3x² + 5x + 6  
P₂(x) = 6x² + 8x + 2  

Polynomials can be efficiently represented using a **singly linked list**, where each node contains:  
- **Coefficient** – numerical value associated with the term.  
- **Exponent** – power of the variable.  
- **Next** – pointer to the next term.  

In polynomial addition, terms having the **same exponent** are added together.  
Using linked lists allows dynamic representation of polynomials with varying degrees and efficient insertion and traversal operations.

This approach demonstrates the use of linked list traversal, conditional logic, and dynamic memory allocation in C++.

---

## Algorithm  

1. Start the program.  
2. Define a structure `Node` containing three fields: `coeff`, `pow`, and `next`.  
3. Create a class `Polynomial` to perform the following operations:  
   - `create()` → Accept polynomial terms from the user.  
   - `display()` → Display the polynomial in proper format.  
   - `add()` → Add two polynomial lists and return the result list.  
4. In `add()`, traverse both lists simultaneously:  
   - If powers are equal, add coefficients.  
   - If one power is greater, copy that term as is.  
5. Display the result polynomial.  
6. Stop the program.  

---

## Code  

```cpp

#include <iostream>
using namespace std;

class Node {
public:
    int coeff;
    int pow;
    Node* next;
    Node(int c, int p) {
        coeff = c;
        pow = p;
        next = nullptr;
    }
};

class Polynomial {
public:
    Node* head;
    Polynomial() {
        head = nullptr;
    }

    void create_rsp() {
        int n_rsp, c_rsp, p_rsp;
        cout << "Enter number of terms: ";
        cin >> n_rsp;
        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
            cout << "Enter coefficient and power of term " << i_rsp + 1 << ": ";
            cin >> c_rsp >> p_rsp;
            insertTerm_rsp(c_rsp, p_rsp);
        }
    }

    void insertTerm_rsp(int c_rsp, int p_rsp) {
        Node* newNode_rsp = new Node(c_rsp, p_rsp);
        if (!head || head->pow < p_rsp) {
            newNode_rsp->next = head;
            head = newNode_rsp;
            return;
        }
        Node* temp_rsp = head;
        while (temp_rsp->next && temp_rsp->next->pow > p_rsp)
            temp_rsp = temp_rsp->next;

        if (temp_rsp->pow == p_rsp)
            temp_rsp->coeff += c_rsp;
        else {
            newNode_rsp->next = temp_rsp->next;
            temp_rsp->next = newNode_rsp;
        }
    }

    void display_rsp() {
        Node* temp_rsp = head;
        while (temp_rsp) {
            cout << temp_rsp->coeff << "x^" << temp_rsp->pow;
            if (temp_rsp->next)
                cout << " + ";
            temp_rsp = temp_rsp->next;
        }
        cout << endl;
    }

    Polynomial add_rsp(Polynomial P2_rsp) {
        Polynomial result_rsp;
        Node* p1_rsp = head;
        Node* p2_rsp = P2_rsp.head;

        while (p1_rsp && p2_rsp) {
            if (p1_rsp->pow == p2_rsp->pow) {
                result_rsp.insertTerm_rsp(p1_rsp->coeff + p2_rsp->coeff, p1_rsp->pow);
                p1_rsp = p1_rsp->next;
                p2_rsp = p2_rsp->next;
            } else if (p1_rsp->pow > p2_rsp->pow) {
                result_rsp.insertTerm_rsp(p1_rsp->coeff, p1_rsp->pow);
                p1_rsp = p1_rsp->next;
            } else {
                result_rsp.insertTerm_rsp(p2_rsp->coeff, p2_rsp->pow);
                p2_rsp = p2_rsp->next;
            }
        }

        while (p1_rsp) {
            result_rsp.insertTerm_rsp(p1_rsp->coeff, p1_rsp->pow);
            p1_rsp = p1_rsp->next;
        }

        while (p2_rsp) {
            result_rsp.insertTerm_rsp(p2_rsp->coeff, p2_rsp->pow);
            p2_rsp = p2_rsp->next;
        }

        return result_rsp;
    }
};

int main() {
    Polynomial P1_rsp, P2_rsp, sum_rsp;

    cout << "Enter first polynomial:" << endl;
    P1_rsp.create_rsp();

    cout << "Enter second polynomial:" << endl;
    P2_rsp.create_rsp();

    cout << "\nFirst Polynomial: ";
    P1_rsp.display_rsp();

    cout << "Second Polynomial: ";
    P2_rsp.display_rsp();

    sum_rsp = P1_rsp.add_rsp(P2_rsp);

    cout << "\nSum of Polynomials: ";
    sum_rsp.display_rsp();

    return 0;
}

```
## Sample Output 

Enter first polynomial:
Enter number of terms: 3  
Enter coefficient and power of term 1: 3 2  
Enter coefficient and power of term 2: 5 1  
Enter coefficient and power of term 3: 6 0  

Enter second polynomial:
Enter number of terms: 3  
Enter coefficient and power of term 1: 6 2  
Enter coefficient and power of term 2: 8 1  
Enter coefficient and power of term 3: 2 0  

First Polynomial: 
`3x^2 + 5x^1 + 6x^0`

Second Polynomial: 
`6x^2 + 8x^1 + 2x^0`

Resultant Polynomial after Addition: 
`9x^2 + 13x^1 + 8x^0`


## Observation

The program successfully represents and adds two polynomials using singly linked lists. Each term is stored as a node containing its coefficient and exponent. During addition, terms with equal powers are combined, while unmatched terms are directly appended to the result list. The program demonstrates the efficient use of linked lists, dynamic memory allocation, and conditional logic in performing polynomial operations in C++.