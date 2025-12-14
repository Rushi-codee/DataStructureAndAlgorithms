# Assignment 12: Ticket Reservation System for Galaxy Multiplex  

---

## Title  
**Implementation of a Ticket Reservation System for Galaxy Multiplex using Doubly Circular Linked List**

---

## Aim  
To implement a **Ticket Reservation System** for *Galaxy Multiplex* using **Doubly Circular Linked Lists** in C++.  
The system should display the current seat status, allow users to book one or more seats, and cancel existing bookings.

---

## Theory  

A **Doubly Circular Linked List (DCLL)** is a type of linked data structure where each node contains three fields — data, a pointer to the next node, and a pointer to the previous node. The **last node connects back to the first**, making the list circular in nature. This ensures that traversal is possible in both directions without a NULL pointer, allowing efficient seat management.  

In the *Galaxy Multiplex Ticket Reservation System*, each **row** of the cinema hall is represented as a **doubly circular linked list** of 8 seats, while an **array of head pointers** maintains 8 such rows. Each node (seat) stores its seat number and booking status (`Booked` or `Available`).  

Initially, some seats are marked as randomly booked. The system then allows users to perform three main operations:
1. **Display Seats:** Traverse each row and show the seat availability (`[O]` for available, `[X]` for booked).
2. **Book Seats:** Update the booking status of selected seats from available to booked.
3. **Cancel Booking:** Revert the seat status back to available when canceled.  

This structure efficiently models a real-world seating arrangement, as it supports dynamic updates and bidirectional traversal. It demonstrates how linked data structures can be applied to practical systems like theater reservation and airline ticket booking.

---

## Algorithm  

1. Start the program.  
2. Define a `Seat` class with seat number, booking status, and pointers (`next`, `prev`).  
3. Create an array of 8 head pointers (one for each row).  
4. For each row:
   - Initialize 8 seats as a **doubly circular linked list**.  
   - Randomly mark 2–3 seats as booked.  
5. Implement the following functions:
   - `displaySeats()` – Display current booking status for all rows.  
   - `bookSeat()` – Allow the user to select a row and seat number to book.  
   - `cancelSeat()` – Allow the user to cancel an existing booking.  
6. Use a menu-driven loop to perform the operations.  
7. Stop the program when the user chooses to exit.  

---

## Code  

```cpp
#include <iostream>
#include <cstdlib>
using namespace std;

class Seat_rsp {
public:
    int seatNo_rsp;
    bool booked_rsp;
    Seat_rsp* next_rsp;
    Seat_rsp* prev_rsp;

    Seat_rsp(int num_rsp) {
        seatNo_rsp = num_rsp;
        booked_rsp = false;
        next_rsp = prev_rsp = nullptr;
    }
};

class Multiplex_rsp {
private:
    Seat_rsp* head_rsp[8]; 

public:
    Multiplex_rsp() {
        for (int i = 0; i < 8; i++) {
            head_rsp[i] = nullptr;
            createRow_rsp(i);
        }
    }

    void createRow_rsp(int row_rsp) {
        Seat_rsp* first_rsp = nullptr;
        Seat_rsp* last_rsp = nullptr;

        for (int i = 1; i <= 8; i++) {
            Seat_rsp* newSeat_rsp = new Seat_rsp(i);
            if (!first_rsp) {
                first_rsp = newSeat_rsp;
                last_rsp = newSeat_rsp;
            } else {
                last_rsp->next_rsp = newSeat_rsp;
                newSeat_rsp->prev_rsp = last_rsp;
                last_rsp = newSeat_rsp;
            }
        }

     
        first_rsp->prev_rsp = last_rsp;
        last_rsp->next_rsp = first_rsp;

        head_rsp[row_rsp] = first_rsp;

       
        for (int j = 0; j < 3; j++) {
            int randomSeat_rsp = rand() % 8 + 1;
            Seat_rsp* temp_rsp = head_rsp[row_rsp];
            for (int k = 1; k < randomSeat_rsp; k++)
                temp_rsp = temp_rsp->next_rsp;
            temp_rsp->booked_rsp = true;
        }
    }

    
    void displaySeats_rsp() {
        cout << "\n--- Galaxy Multiplex Seat Status ---\n";
        for (int i = 0; i < 8; i++) {
            cout << "Row " << i + 1 << ": ";
            Seat_rsp* temp_rsp = head_rsp[i];
            for (int j = 0; j < 8; j++) {
                if (temp_rsp->booked_rsp)
                    cout << "[X] ";
                else
                    cout << "[O] ";
                temp_rsp = temp_rsp->next_rsp;
            }
            cout << endl;
        }
    }

    void bookSeat_rsp(int row_rsp, int seat_rsp) {
        if (row_rsp < 1 || row_rsp > 8 || seat_rsp < 1 || seat_rsp > 8) {
            cout << "Invalid row or seat number.\n";
            return;
        }

        Seat_rsp* temp_rsp = head_rsp[row_rsp - 1];
        for (int i = 1; i < seat_rsp; i++)
            temp_rsp = temp_rsp->next_rsp;

        if (temp_rsp->booked_rsp) {
            cout << "Seat already booked!\n";
        } else {
            temp_rsp->booked_rsp = true;
            cout << "Seat Row " << row_rsp << " Seat " << seat_rsp << " booked successfully!\n";
        }
    }

    
    void cancelSeat_rsp(int row_rsp, int seat_rsp) {
        if (row_rsp < 1 || row_rsp > 8 || seat_rsp < 1 || seat_rsp > 8) {
            cout << "Invalid row or seat number.\n";
            return;
        }

        Seat_rsp* temp_rsp = head_rsp[row_rsp - 1];
        for (int i = 1; i < seat_rsp; i++)
            temp_rsp = temp_rsp->next_rsp;

        if (!temp_rsp->booked_rsp) {
            cout << "Seat is not booked!\n";
        } else {
            temp_rsp->booked_rsp = false;
            cout << "Booking canceled for Row " << row_rsp << " Seat " << seat_rsp << ".\n";
        }
    }
};

int main() {
    Multiplex_rsp m_rsp;
    int choice_rsp, row_rsp, seat_rsp;

    cout << "=== Galaxy Multiplex Ticket Reservation System ===\n";
    do {
        cout << "\n1. Display Seat Status\n2. Book Seat\n3. Cancel Seat\n4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_rsp;

        switch (choice_rsp) {
        case 1:
            m_rsp.displaySeats_rsp();
            break;
        case 2:
            cout << "Enter Row (1-8): ";
            cin >> row_rsp;
            cout << "Enter Seat (1-8): ";
            cin >> seat_rsp;
            m_rsp.bookSeat_rsp(row_rsp, seat_rsp);
            break;
        case 3:
            cout << "Enter Row (1-8): ";
            cin >> row_rsp;
            cout << "Enter Seat (1-8): ";
            cin >> seat_rsp;
            m_rsp.cancelSeat_rsp(row_rsp, seat_rsp);
            break;
        case 4:
            cout << "Exiting... Thank you!\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice_rsp != 4);

    return 0;
}

```
## Sample Output 
=== Galaxy Multiplex Ticket Reservation System ===

Display Seat Status  
1.Book Seat  
2.Cancel Seat  
3.Exit  
Enter your choice: 1  

---

### Galaxy Multiplex Seat Status  
Row 1: [O] [X] [O] [X] [O] [O] [X] [O]  
Row 2: [O] [X] [O] [O] [X] [O] [O] [O]  
Row 3: [O] [O] [X] [O] [O] [O] [X] [O]  
Row 4: [X] [X] [O] [O] [O] [O] [O] [O]  
Row 5: [O] [X] [O] [X] [O] [O] [O] [O]  
Row 6: [O] [O] [O] [X] [O] [O] [X] [O]  
Row 7: [O] [O] [O] [X] [X] [O] [O] [X]  
Row 8: [O] [X] [O] [O] [X] [O] [X] [O]  

---

Display Seat Status  
1.Book Seat  
2.Cancel Seat  
3.Exit  
Enter your choice: 2  
Enter Row (1-8): 5  
Enter Seat (1-8): 1  
**Seat Row 5 Seat 1 booked successfully!**

---

1.Display Seat Status  
2.Book Seat  
3.Cancel Seat  
Exit  
Enter your choice: 1  

### Galaxy Multiplex Seat Status  
Row 1: [O] [X] [O] [X] [O] [O] [X] [O]  
Row 2: [O] [X] [O] [O] [X] [O] [O] [O]  
Row 3: [O] [O] [X] [O] [O] [O] [X] [O]  
Row 4: [X] [X] [O] [O] [O] [O] [O] [O]  
Row 5: [X] [X] [O] [X] [O] [O] [O] [O]  
Row 6: [O] [O] [O] [X] [O] [O] [X] [O]  
Row 7: [O] [O] [O] [X] [X] [O] [O] [X]  
Row 8: [O] [X] [O] [O] [X] [O] [X] [O]  

---

Display Seat Status  
1.Book Seat  
2.Cancel Seat  
3.Exit  
Enter your choice: 3  
Enter Row (1-8): 5  
Enter Seat (1-8): 1  
**Booking canceled for Row 5 Seat 1.**

---

Display Seat Status  
1.Book Seat  
2.Cancel Seat  
3.Exit  
Enter your choice: 1  

### Galaxy Multiplex Seat Status  
Row 1: [O] [X] [O] [X] [O] [O] [X] [O]  
Row 2: [O] [X] [O] [O] [X] [O] [O] [O]  
Row 3: [O] [O] [X] [O] [O] [O] [X] [O]  
Row 4: [X] [X] [O] [O] [O] [O] [O] [O]  
Row 5: [O] [X] [O] [X] [O] [O] [O] [O]  
Row 6: [O] [O] [O] [X] [O] [O] [X] [O]  
Row 7: [O] [O] [O] [X] [X] [O] [O] [X]  
Row 8: [O] [X] [O] [O] [X] [O] [X] [O]  

---

Display Seat Status  
1.Book Seat  
2.Cancel Seat  
3.Exit  
Enter your choice: 4  
**Exiting... Thank you!**

## Observation  

The project successfully models a **movie ticket reservation system** using a **doubly circular linked list**. Each seat nodecontains details of seat availability and links to both previous and next seats, ensuring circular connectivity.The program accurately handles operations such as **displaying seat status**, **booking**, and **canceling** seats dynamically.The use of an **array of head pointers** for rows provides an efficient way to manage multiple seat lists independently.Random pre-booking initialization demonstrates real-life theater scenarios.The output verifies that all operations — booking, canceling, and displaying — function correctly.The implementation effectively demonstrates the importance of linked lists in reservation management systems.  


