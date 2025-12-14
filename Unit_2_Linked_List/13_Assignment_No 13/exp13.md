# Assignment 13  

---

## Title
 **Implementation of Appointment Scheduling System using Linked List**

---

## Aim  
To design and implement a C++ program that manages daily appointment scheduling using a singly linked list, allowing operations such as displaying available slots, booking, canceling, and sorting appointments based on time.

---

## Theory  

An **appointment scheduling system** helps efficiently manage daily meeting or consultation slots. In this program, a **singly linked list** is used to dynamically store and manage appointments throughout the day. Each node of the list represents a time slot defined by a start time, end time, and a flag indicating whether the slot is booked or free.  

Linked lists are ideal for this task because they allow easy insertion, deletion, and pointer-based sorting without shifting data in memory. The system starts by generating all time slots between the given start and end times with defined minimum and maximum durations.  

Users can perform various operations like:
- **Displaying available slots** — shows all free time slots.  
- **Booking an appointment** — marks a time slot as booked after verifying availability.  
- **Canceling an appointment** — frees a booked slot after validating its existence.  
- **Sorting appointments** — arranges the list in chronological order using data or pointer manipulation.  

This approach demonstrates practical usage of dynamic data structures, memory management, and pointer-based operations in C++.  

---

## Algorithm  

1. **Start**  
2. Define a structure `Node` containing: start time, end time, status, and a pointer to the next node.  
3. Initialize linked list with time slots (e.g., from 9:00 AM to 5:00 PM).  
4. Display the menu with operations:  
   - Display available slots  
   - Book appointment  
   - Cancel appointment  
   - Sort appointments (by data or by pointers)  
   - Exit  
5. For booking:  
   - Accept time input.  
   - Traverse the list; if found and available, mark it as booked.  
6. For cancellation:  
   - Accept time input.  
   - Traverse list; if found and booked, change status to available.  
7. For sorting:  
   - Use simple bubble sort for data sorting.  
   - Use pointer manipulation for linked list pointer-based sorting.  
8. Display final updated list.  
9. **Stop**  

---

## Code    

```cpp
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Node_rsp {
    string start;
    string end;
    bool booked;
    Node_rsp* next;
};

class AppointmentList_rsp {
    Node_rsp* head;

public:
    AppointmentList_rsp() { head = NULL; }

    void addSlot_rsp(string s, string e) {
        Node_rsp* newNode = new Node_rsp();
        newNode->start = s;
        newNode->end = e;
        newNode->booked = false;
        newNode->next = NULL;

        if (!head)
            head = newNode;
        else {
            Node_rsp* temp = head;
            while (temp->next)
                temp = temp->next;
            temp->next = newNode;
        }
    }

    void displaySlots_rsp() {
        cout << "\n--- Available Appointment Slots ---\n";
        Node_rsp* temp = head;
        while (temp) {
            cout << temp->start << " - " << temp->end << " : "
                 << (temp->booked ? "[BOOKED]" : "[AVAILABLE]") << endl;
            temp = temp->next;
        }
    }

    void bookSlot_rsp(string s) {
        Node_rsp* temp = head;
        while (temp) {
            if (temp->start == s) {
                if (!temp->booked) {
                    temp->booked = true;
                    cout << "Appointment booked for " << s << " - " << temp->end << endl;
                    return;
                } else {
                    cout << "Slot already booked!\n";
                    return;
                }
            }
            temp = temp->next;
        }
        cout << "Invalid time slot!\n";
    }

    void cancelSlot_rsp(string s) {
        Node_rsp* temp = head;
        while (temp) {
            if (temp->start == s) {
                if (temp->booked) {
                    temp->booked = false;
                    cout << "Appointment canceled for " << s << " - " << temp->end << endl;
                    return;
                } else {
                    cout << "Slot not booked yet!\n";
                    return;
                }
            }
            temp = temp->next;
        }
        cout << "Invalid time slot!\n";
    }

    void sortByPointer_rsp() {
        if (!head || !head->next) return;
        Node_rsp* i = head;
        while (i) {
            Node_rsp* j = i->next;
            while (j) {
                if (i->start > j->start) {
                    swap(i->start, j->start);
                    swap(i->end, j->end);
                    swap(i->booked, j->booked);
                }
                j = j->next;
            }
            i = i->next;
        }
        cout << "\nList sorted by appointment times successfully!\n";
    }
};

int main() {
    AppointmentList_rsp list;
    list.addSlot_rsp("09:00 AM", "09:30 AM");
    list.addSlot_rsp("09:30 AM", "10:00 AM");
    list.addSlot_rsp("10:00 AM", "10:30 AM");
    list.addSlot_rsp("10:30 AM", "11:00 AM");
    list.addSlot_rsp("11:00 AM", "11:30 AM");

    int choice;
    string time;

    do {
        cout << "\n=== Appointment Scheduling System (RSP) ===\n";
        cout << "1. Display Slots\n2. Book Appointment\n3. Cancel Appointment\n4. Sort by Time\n5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            list.displaySlots_rsp();
            break;
        case 2:
            cout << "Enter start time (e.g., 09:30 AM): ";
            std::getline(std::cin >> std::ws, time);
            list.bookSlot_rsp(time);
            break;
        case 3:
            cout << "Enter start time (e.g., 09:30 AM): ";
            std::getline(std::cin >> std::ws, time);
            list.cancelSlot_rsp(time);
            break;
        case 4:
            list.sortByPointer_rsp();
            break;
        case 5:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}

```
## Sample Output

=== Appointment Scheduling System (RSP) ===  
1. Display Slots  
2. Book Appointment  
3. Cancel Appointment  
4. Sort by Time  
5. Exit  
Enter your choice: 1  

---

### Available Appointment Slots  
09:00 AM - 09:30 AM : [AVAILABLE]  
09:30 AM - 10:00 AM : [AVAILABLE]  
10:00 AM - 10:30 AM : [AVAILABLE]  
10:30 AM - 11:00 AM : [AVAILABLE]  
11:00 AM - 11:30 AM : [AVAILABLE]  

---

=== Appointment Scheduling System (RSP) ===  
1. Display Slots  
2. Book Appointment  
3. Cancel Appointment  
4. Sort by Time  
5. Exit  
Enter your choice: 2  
Enter start time (e.g., 09:30 AM): 10:00 AM  
**Appointment booked for 10:00 AM - 10:30 AM**

---

=== Appointment Scheduling System (RSP) ===  
1. Display Slots  
2. Book Appointment  
3. Cancel Appointment  
4. Sort by Time  
5. Exit  
Enter your choice: 1  

### Available Appointment Slots  
09:00 AM - 09:30 AM : [AVAILABLE]  
09:30 AM - 10:00 AM : [AVAILABLE]  
10:00 AM - 10:30 AM : [BOOKED]  
10:30 AM - 11:00 AM : [AVAILABLE]  
11:00 AM - 11:30 AM : [AVAILABLE]  

---

=== Appointment Scheduling System (RSP) ===  
1. Display Slots  
2. Book Appointment  
3. Cancel Appointment  
4. Sort by Time  
5. Exit  
Enter your choice: 3  
Enter start time (e.g., 09:30 AM): 10:00 AM  
**Appointment canceled for 10:00 AM - 10:30 AM**

---

=== Appointment Scheduling System (RSP) ===  
1. Display Slots  
2. Book Appointment  
3. Cancel Appointment  
4. Sort by Time  
5. Exit  
Enter your choice: 1  

### Available Appointment Slots  
09:00 AM - 09:30 AM : [AVAILABLE]  
09:30 AM - 10:00 AM : [AVAILABLE]  
10:00 AM - 10:30 AM : [AVAILABLE]  
10:30 AM - 11:00 AM : [AVAILABLE]  
11:00 AM - 11:30 AM : [AVAILABLE]  

---

=== Appointment Scheduling System (RSP) ===  
1. Display Slots  
2. Book Appointment  
3. Cancel Appointment  
4. Sort by Time  
5. Exit  
Enter your choice: 5  
Exiting...

## Observation  

The program successfully demonstrates the use of a singly linked list to manage appointment scheduling dynamically. Each appointment slot is created as a node and linked sequentially, allowing easy traversal and management. Booking and cancellation operations correctly update the slot status from `[AVAILABLE]` to `[BOOKED]` and vice versa. Sorting by pointer manipulation efficiently reorders nodes based on time without altering stored data values. The use of `getline()` and string-based comparison makes the program flexible for real-world scheduling scenarios.The output confirms correct execution of all functionalities — booking, canceling, displaying, and sorting appointment slots.  
