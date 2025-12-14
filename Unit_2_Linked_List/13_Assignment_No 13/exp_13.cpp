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
