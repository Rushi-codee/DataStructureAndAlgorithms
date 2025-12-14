# Assignment 26: Patient Management System using Queue (First-Come, First-Served)

---

## Title  
Implementation of a Patient Management System using Queue in C++

---

## Aim  
To develop a C++ program that maintains a list of patients checking into a medical clinic, assigning them to doctors on a **First-Come, First-Served (FCFS)** basis using a **queue data structure** implemented with linked lists.

---

## Theory  
A queue is a linear data structure that follows the **FIFO (First In, First Out)** principle — meaning the first element inserted is the first to be removed. Queues are widely used in real-world systems where tasks or entities are processed sequentially in the order of arrival.  

In this program, the queue is used to simulate a patient management system in a medical clinic. Each patient is represented as a node in a **linked list**, containing their name and a pointer to the next patient. The **front** of the queue represents the first patient to be served, while the **rear** represents the most recently added patient.  

Using a linked list to implement the queue provides **dynamic memory allocation**, meaning there is no need to define the number of patients beforehand — the queue grows or shrinks as patients check in or are attended by doctors.  

This system demonstrates practical applications of queues in real-world scheduling systems such as hospitals, ticket booking counters, and service centers. It efficiently handles patient flow by ensuring fair service order and preventing patient skipping.  

### Major Operations:
1. **Check-In (Enqueue):** Adds a new patient to the queue (end).  
2. **Assign Doctor (Dequeue):** Removes and assigns the front-most patient to a doctor.  
3. **Display Queue:** Lists all patients currently waiting.  
4. **IsEmpty:** Checks if the queue is empty.  

The concept emphasizes **pointer manipulation, dynamic allocation, and sequential service management**, making it an ideal example of the queue data structure in operation.

---

## Algorithm  

1. Start the program.  
2. Define a `Node` structure with data fields for **patient name** and a pointer to the **next** node.  
3. Create a `PatientQueue` class with two pointers:  
   - `front` → Points to the first patient in the queue.  
   - `rear` → Points to the last patient in the queue.  
4. Implement the following operations:  
   - **checkIn()** → Add a new patient to the rear of the queue.  
   - **assignDoctor()** → Remove the patient at the front of the queue and assign them to a doctor.  
   - **display()** → Display all patients currently waiting.  
   - **isEmpty()** → Return `true` if no patients are in the queue.  
5. In the `main()` function, display a menu for user interaction.  
6. Allow repeated operations until the user chooses to exit.  
7. Stop the program.

---

## Code  

```cpp

#include <iostream>
#include <string>
using namespace std;

struct Patient {
    string name_rsp;
    int age_rsp;
    string symptoms_rsp;
    Patient* next_rsp;
};

class PatientQueue {
private:
    Patient* front_rsp;
    Patient* rear_rsp;

public:
    PatientQueue() {
        front_rsp = rear_rsp = nullptr;
    }

    void enqueue_rsp(string name_rsp, int age_rsp, string symptoms_rsp) {
        Patient* newPatient_rsp = new Patient{name_rsp, age_rsp, symptoms_rsp, nullptr};
        if (rear_rsp == nullptr) {
            front_rsp = rear_rsp = newPatient_rsp;
        } else {
            rear_rsp->next_rsp = newPatient_rsp;
            rear_rsp = newPatient_rsp;
        }
        cout << "Patient " << name_rsp << " checked in.\n";
    }

    void dequeue_rsp() {
        if (front_rsp == nullptr) {
            cout << "No patients in queue.\n";
            return;
        }
        Patient* temp_rsp = front_rsp;
        cout << "Assigning patient to doctor:\n";
        cout << "Name: " << temp_rsp->name_rsp << "\nAge: " << temp_rsp->age_rsp 
             << "\nSymptoms: " << temp_rsp->symptoms_rsp << "\n";
        front_rsp = front_rsp->next_rsp;
        if (front_rsp == nullptr) rear_rsp = nullptr;
        delete temp_rsp;
    }

    void display_rsp() {
        if (front_rsp == nullptr) {
            cout << "No patients waiting.\n";
            return;
        }
        cout << "Waiting Patients:\n";
        Patient* temp_rsp = front_rsp;
        while (temp_rsp != nullptr) {
            cout << "- " << temp_rsp->name_rsp << " (" << temp_rsp->age_rsp 
                 << "): " << temp_rsp->symptoms_rsp << "\n";
            temp_rsp = temp_rsp->next_rsp;
        }
    }

    ~PatientQueue() {
        while (front_rsp != nullptr) {
            Patient* temp_rsp = front_rsp;
            front_rsp = front_rsp->next_rsp;
            delete temp_rsp;
        }
    }
};

int main() {
    PatientQueue clinic_rsp;
    int choice_rsp;

    do {
        cout << "\n--- Medical Clinic Menu ---\n";
        cout << "1. Check-in Patient\n";
        cout << "2. Assign Patient to Doctor\n";
        cout << "3. View Waiting Patients\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_rsp;
        cin.ignore();

        if (choice_rsp == 1) {
            string name_rsp, symptoms_rsp;
            int age_rsp;
            cout << "Enter name: ";
            getline(cin, name_rsp);
            cout << "Enter age: ";
            cin >> age_rsp;
            cin.ignore();
            cout << "Enter symptoms: ";
            getline(cin, symptoms_rsp);
            clinic_rsp.enqueue_rsp(name_rsp, age_rsp, symptoms_rsp);
        } 
        else if (choice_rsp == 2) {
            clinic_rsp.dequeue_rsp();
        } 
        else if (choice_rsp == 3) {
            clinic_rsp.display_rsp();
        } 
        else if (choice_rsp == 4) {
            cout << "Exiting system.\n";
        } 
        else {
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice_rsp != 4);

    return 0;
}

```
## Sample Output 

 --- Medical Clinic Menu ---
1. Check-in Patient  
2. Assign Patient to Doctor  
3. View Waiting Patients  
4. Exit  

Enter your choice: 1  
Enter name: abc  
Enter age: 19  
Enter symptoms: xyz  
Patient abc checked in.

 --- Medical Clinic Menu --- 
1. Check-in Patient  
2. Assign Patient to Doctor  
3. View Waiting Patients  
4. Exit  

Enter your choice: 1  
Enter name: pqr  
Enter age: 22  
Enter symptoms: fever  
Patient pqr checked in.

 --- Medical Clinic Menu --- 
1. Check-in Patient  
2. Assign Patient to Doctor  
3. View Waiting Patients  
4. Exit  

Enter your choice: 3  
Waiting Patients:
- abc (19) : xyz  
- pqr (22) : fever  

 --- Medical Clinic Menu ---
1. Check-in Patient  
2. Assign Patient to Doctor  
3. View Waiting Patients  
4. Exit  

Enter your choice: 2  
Assigning Patient to Doctor:
- Name: abc  
- Age: 19  
- Symptoms: xyz  

--- Medical Clinic Menu ---
1. Check-in Patient  
2. Assign Patient to Doctor  
3. View Waiting Patients  
4. Exit  

Enter your choice: 3  
Waiting Patients:
- pqr (22) : fever  

 --- Medical Clinic Menu ---
1. Check-in Patient  
2. Assign Patient to Doctor  
3. View Waiting Patients  
4. Exit  

Enter your choice: 4  
Exiting system.


## Observation

The program successfully implements a queue-based patient management system where patients are served on a First-Come, First-Served basis. It demonstrates the use of dynamic memory allocation and pointer manipulation through linked lists. Each operation, such as patient check-in, assignment to a doctor, and displaying the queue, functions efficiently. The system accurately models real-world queue handling in hospitals and clinics, ensuring fairness and sequential service order while optimizing memory usage.