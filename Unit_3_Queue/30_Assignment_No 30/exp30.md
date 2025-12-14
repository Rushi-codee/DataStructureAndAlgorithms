# 📘 Assignment 30: Call Center Queue Management Using Linked List  

---

## Title  
Implementation of Call Center Queue System Using Linked List.

---

## Aim  
To implement a queue system using a linked list for managing incoming customer calls at a call center. The system should allow customer calls to be added (enqueued) as they arrive and handled (dequeued) by service agents in a first-come, first-served (FCFS) order.  

---

## Theory  
A queue is a linear data structure that follows the FIFO (First In, First Out) principle, meaning the first element added is the first to be removed.  

In a **linked list-based queue**, each element (or call record) is stored in a dynamically created node containing:  
- **Customer name or ID** (data)  
- **Pointer to the next node** (next)  

Operations performed:  
1. **Enqueue:** Add a new call (node) to the rear of the queue when a customer calls.  
2. **Dequeue:** Remove the call from the front when a customer service agent answers.  
3. **Display:** Show all waiting customers in the queue.  
4. **Check for empty queue:** If no customers are waiting, the system waits for new calls.  

This program demonstrates how linked lists provide **dynamic memory allocation**, avoiding fixed-size limitations of arrays while maintaining efficient queue management for real-time systems like call centers.

---

## Algorithm  

1. Start the program.  
2. Define a `Node` structure with data fields: `customerName` and pointer `next`.  
3. Initialize `front` and `rear` pointers as `NULL`.  
4. For **enqueue** operation:  
   - Create a new node and insert it at the rear of the queue.  
5. For **dequeue** operation:  
   - Remove and display the call at the front of the queue.  
6. For **display** operation:  
   - Traverse from `front` to `rear`, printing all customers waiting.  
7. Repeat operations using a menu-driven interface until the user exits.  

---

## Code  

```cpp
#include <iostream>
#include <string>
using namespace std;

struct CallNode {
    string customerName_rsp;
    string issue_rsp;
    CallNode* next_rsp;

    CallNode(string name_rsp, string issue_rsp) {
        this->customerName_rsp = name_rsp;
        this->issue_rsp = issue_rsp;
        this->next_rsp = nullptr;
    }
};

class CallQueue {
private:
    CallNode* front_rsp;
    CallNode* rear_rsp;

public:
    CallQueue() {
        front_rsp = rear_rsp = nullptr;
    }

   
    void enqueue_rsp(string name_rsp, string issue_rsp) {
        CallNode* newNode_rsp = new CallNode(name_rsp, issue_rsp);
        if (rear_rsp == nullptr) {
            front_rsp = rear_rsp = newNode_rsp;
        } else {
            rear_rsp->next_rsp = newNode_rsp;
            rear_rsp = newNode_rsp;
        }
        cout << "Call from " << name_rsp << " added to the queue.\n";
    }

    void dequeue_rsp() {
        if (front_rsp == nullptr) {
            cout << "No calls in queue. Waiting for new calls...\n";
            return;
        }
        CallNode* temp_rsp = front_rsp;
        cout << "Serving customer: " << temp_rsp->customerName_rsp << "\nIssue: " << temp_rsp->issue_rsp << "\n";
        front_rsp = front_rsp->next_rsp;
        if (front_rsp == nullptr)
            rear_rsp = nullptr;
        delete temp_rsp;
    }

    void display_rsp() {
        if (front_rsp == nullptr) {
            cout << "No pending calls.\n";
            return;
        }
        cout << "Pending Calls:\n";
        CallNode* temp_rsp = front_rsp;
        while (temp_rsp != nullptr) {
            cout << "- " << temp_rsp->customerName_rsp << " (" << temp_rsp->issue_rsp << ")\n";
            temp_rsp = temp_rsp->next_rsp;
        }
    }


    ~CallQueue() {
        while (front_rsp != nullptr) {
            CallNode* temp_rsp = front_rsp;
            front_rsp = front_rsp->next_rsp;
            delete temp_rsp;
        }
    }
};

int main() {
    CallQueue callCenter_rsp;
    int choice_rsp;
    string name_rsp, issue_rsp;

    do {
        cout << "\n=== Call Center Queue System ===\n";
        cout << "1. Add Customer Call\n";
        cout << "2. Serve Next Call\n";
        cout << "3. Show Pending Calls\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_rsp;
        cin.ignore();

        switch (choice_rsp) {
        case 1:
            cout << "Enter customer name: ";
            getline(cin, name_rsp);
            cout << "Enter issue: ";
            getline(cin, issue_rsp);
            callCenter_rsp.enqueue_rsp(name_rsp, issue_rsp);
            break;
        case 2:
            callCenter_rsp.dequeue_rsp();
            break;
        case 3:
            callCenter_rsp.display_rsp();
            break;
        case 4:
            cout << "Exiting Call Center System...\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice_rsp != 4);

    return 0;
}
```

## Sample Output  

=== Call Center Queue System ===  
1. Add Customer Call  
2. Serve Next Call  
3. Show Pending Calls  
4. Exit  
Enter your choice: 1  
Enter customer name: XYZ  
Enter issue: internet not working  
Call from XYZ added to the queue.  

=== Call Center Queue System ===  
1. Add Customer Call  
2. Serve Next Call  
3. Show Pending Calls  
4. Exit  
Enter your choice: 1  
Enter customer name: ABC  
Enter issue: Slow Connection  
Call from ABC added to the queue.  

=== Call Center Queue System ===  
1. Add Customer Call  
2. Serve Next Call  
3. Show Pending Calls  
4. Exit  
Enter your choice: 1  
Enter customer name: LMN  
Enter issue: Unable to login to account  
Call from LMN added to the queue.  

=== Call Center Queue System ===  
1. Add Customer Call  
2. Serve Next Call  
3. Show Pending Calls  
4. Exit  
Enter your choice: 3  
Pending Calls:  
- XYZ (internet not working)  
- ABC (Slow Connection)  
- LMN (Unable to login to account)  

=== Call Center Queue System ===  
1. Add Customer Call  
2. Serve Next Call  
3. Show Pending Calls  
4. Exit  
Enter your choice: 2  
Serving customer: XYZ  
Issue: internet not working  

=== Call Center Queue System ===  
1. Add Customer Call  
2. Serve Next Call  
3. Show Pending Calls  
4. Exit  
Enter your choice: 3  
Pending Calls:  
- ABC (Slow Connection)  
- LMN (Unable to login to account)  

=== Call Center Queue System ===  
1. Add Customer Call  
2. Serve Next Call  
3. Show Pending Calls  
4. Exit  
Enter your choice: 2  
Serving customer: ABC  
Issue: Slow Connection  

=== Call Center Queue System ===  
1. Add Customer Call  
2. Serve Next Call  
3. Show Pending Calls  
4. Exit  
Enter your choice: 4  
Exiting Call Center System...

## Observation

The program efficiently implements a queue system using linked lists to simulate real-time call center operations. Calls are added and attended in a first-come, first-served manner, maintaining fairness and efficiency. The dynamic nature of the linked list ensures that the system can handle any number of customer calls without size limitations. The output confirms correct functioning of enqueue, dequeue, and display operations.


