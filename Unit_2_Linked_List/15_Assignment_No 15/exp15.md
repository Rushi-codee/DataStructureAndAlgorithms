# Assignment 15: Binary Number Operations Using Doubly Linked List  

---
## Title
**Implementation of Binary Number Operations using Doubly Linked List**

---

## Aim  
To design and implement a C++ program that stores a binary number using a doubly linked list and performs operations such as calculating the 1’s complement, 2’s complement, and addition of two binary numbers represented as doubly linked lists.

---

## Theory  

A binary number is composed of only two digits — 0 and 1 — and serves as the foundation of digital computation. In this program, a doubly linked list (DLL) is used to represent binary numbers, where each node holds a single bit and pointers to both the previous and next nodes.  

This structure provides bidirectional traversal, which is essential when performing binary addition that starts from the least significant bit (LSB) and moves backward.  

The main operations implemented are:  

- **1’s Complement:** Inverts each bit — 0 becomes 1 and 1 becomes 0.  
- **2’s Complement:** Adds 1 to the 1’s complement to obtain the signed representation used in arithmetic operations.  
- **Binary Addition:** Two binary numbers represented as DLLs are traversed from right to left (LSB to MSB), adding bits along with carry management to produce the correct result.  

Using a doubly linked list makes these operations efficient and dynamic since the size of the binary number can vary, and traversal in both directions simplifies arithmetic manipulation.  

This assignment demonstrates how linked data structures can be applied to simulate low-level binary arithmetic operations dynamically.

---

## Algorithm  

1. **Start**  
2. Define a `Node_rsp` structure with data (bit) and two pointers: `prev` and `next`.  
3. Create a class `Binary_rsp` to handle:  
   - Insertion of bits at the end of the list.  
   - Display of the binary number.  
   - Computation of 1’s and 2’s complements.  
   - Addition of two binary numbers using bit-by-bit traversal.  
4. For **1’s complement**, traverse the list and flip each bit.  
5. For **2’s complement**, obtain 1’s complement and add 1 to the LSB.  
6. For **addition**, start from the last node of both numbers, add bits and carry, store the result in a new list.  
7. Display the computed results.  
8. Stop

---

## Code  

```cpp
#include <iostream>
using namespace std;

struct Node_rsp {
    int bit;
    Node_rsp* prev;
    Node_rsp* next;
};

class Binary_rsp {
    Node_rsp* head;
    Node_rsp* tail;

public:
    Binary_rsp() {
        head = tail = NULL;
    }

    void insertBit_rsp(int b) {
        Node_rsp* newNode = new Node_rsp();
        newNode->bit = b;
        newNode->prev = newNode->next = NULL;

        if (!head)
            head = tail = newNode;
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    void display_rsp() {
        Node_rsp* temp = head;
        while (temp) {
            cout << temp->bit;
            temp = temp->next;
        }
        cout << endl;
    }

    Binary_rsp onesComplement_rsp() {
        Binary_rsp comp;
        Node_rsp* temp = head;
        while (temp) {
            comp.insertBit_rsp(temp->bit == 0 ? 1 : 0);
            temp = temp->next;
        }
        return comp;
    }

    Binary_rsp twosComplement_rsp() {
        Binary_rsp ones = onesComplement_rsp();
        Binary_rsp result;
        Node_rsp* temp = ones.tail;
        int carry = 1;

        while (temp) {
            int sum = temp->bit + carry;
            result.insertFront_rsp(sum % 2);
            carry = sum / 2;
            temp = temp->prev;
        }
        if (carry)
            result.insertFront_rsp(1);

        return result;
    }

    void insertFront_rsp(int b) {
        Node_rsp* newNode = new Node_rsp();
        newNode->bit = b;
        newNode->prev = NULL;
        newNode->next = head;

        if (head)
            head->prev = newNode;
        else
            tail = newNode;

        head = newNode;
    }

    static Binary_rsp add_rsp(Binary_rsp A, Binary_rsp B) {
        Binary_rsp result;
        Node_rsp* p = A.tail;
        Node_rsp* q = B.tail;
        int carry = 0;

        while (p || q || carry) {
            int bitA = p ? p->bit : 0;
            int bitB = q ? q->bit : 0;
            int sum = bitA + bitB + carry;

            result.insertFront_rsp(sum % 2);
            carry = sum / 2;

            if (p) p = p->prev;
            if (q) q = q->prev;
        }
        return result;
    }
};

int main() {
    Binary_rsp bin1, bin2;

    int n1, n2, bit;
    cout << "Enter number of bits in first binary number: ";
    cin >> n1;
    cout << "Enter bits: ";
    for (int i = 0; i < n1; i++) {
        cin >> bit;
        bin1.insertBit_rsp(bit);
    }

    cout << "First Binary Number: ";
    bin1.display_rsp();

    Binary_rsp oneC = bin1.onesComplement_rsp();
    cout << "1's Complement: ";
    oneC.display_rsp();

    Binary_rsp twoC = bin1.twosComplement_rsp();
    cout << "2's Complement: ";
    twoC.display_rsp();

    cout << "\nEnter number of bits in second binary number: ";
    cin >> n2;
    cout << "Enter bits: ";
    for (int i = 0; i < n2; i++) {
        cin >> bit;
        bin2.insertBit_rsp(bit);
    }

    cout << "Second Binary Number: ";
    bin2.display_rsp();

    Binary_rsp sum = Binary_rsp::add_rsp(bin1, bin2);
    cout << "Addition Result: ";
    sum.display_rsp();

    return 0;
}
```
## Sample Output 
Enter number of bits in first binary number: 3  
Enter bits: 1 0 1  
First Binary Number: 101  
1's Complement: 010  
2's Complement: 011  

---

Enter number of bits in second binary number: 3  
Enter bits: 1 1 1  
Second Binary Number: 111  
Addition Result: 1100

## Observation  
The program successfully demonstrates binary number manipulation using a doubly linked list.
Each bit is stored as a separate node, enabling efficient traversal in both directions.
The 1’s complement and 2’s complement are accurately generated by bit inversion and carry addition.
Binary addition is performed using node-by-node traversal from LSB to MSB, correctly handling carry propagation.
This experiment effectively shows how linked structures can be applied for low-level arithmetic operations in a dynamic and memory-efficient manner.