#include <iostream>
#include <string>
using namespace std;

struct Passenger_rsp {
    string name_rsp;
    int age_rsp;
    Passenger_rsp* next_rsp;
};

class PassengerQueue_rsp {
private:
    Passenger_rsp* front_rsp;
    Passenger_rsp* rear_rsp;
    int count_rsp;

public:
    PassengerQueue_rsp() {
        front_rsp = rear_rsp = nullptr;
        count_rsp = 0;
    }

    void enqueue_rsp(string name_rsp, int age_rsp) {
        Passenger_rsp* newPassenger_rsp = new Passenger_rsp{name_rsp, age_rsp, nullptr};
        if (rear_rsp == nullptr) {
            front_rsp = rear_rsp = newPassenger_rsp;
        } else {
            rear_rsp->next_rsp = newPassenger_rsp;
            rear_rsp = newPassenger_rsp;
        }
        count_rsp++;
        cout << "Passenger " << name_rsp << " added to the queue.\n";
    }

    void dequeue_rsp() {
        if (front_rsp == nullptr) {
            cout << "No passengers to serve.\n";
            return;
        }
        Passenger_rsp* temp_rsp = front_rsp;
        cout << "Serving Passenger:\n";
        cout << "Name: " << temp_rsp->name_rsp << "\nAge: " << temp_rsp->age_rsp << endl;
        front_rsp = front_rsp->next_rsp;
        if (front_rsp == nullptr) rear_rsp = nullptr;
        delete temp_rsp;
        count_rsp--;
    }

    void displayFront_rsp() {
        if (front_rsp == nullptr) {
            cout << "No passengers waiting.\n";
            return;
        }
        cout << "Next Passenger:\n";
        cout << "Name: " << front_rsp->name_rsp << "\nAge: " << front_rsp->age_rsp << endl;
    }

    void displayCount_rsp() {
        cout << "Number of passengers left in queue: " << count_rsp << endl;
    }
};

int main() {
    PassengerQueue_rsp queue_rsp;
    int choice_rsp;
    string name_rsp;
    int age_rsp;

    do {
        cout << "\n--- Ticket Counter Menu ---\n";
        cout << "1. Add Passenger\n";
        cout << "2. Serve Passenger\n";
        cout << "3. Show Next Passenger\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_rsp;
        cin.ignore();

        switch (choice_rsp) {
        case 1:
            cout << "Enter passenger name: ";
            getline(cin, name_rsp);
            cout << "Enter age: ";
            cin >> age_rsp;
            queue_rsp.enqueue_rsp(name_rsp, age_rsp);
            break;

        case 2:
            queue_rsp.dequeue_rsp();
            break;

        case 3:
            queue_rsp.displayFront_rsp();
            break;

        case 4:
            cout << "\nExiting system...\n";
            queue_rsp.displayCount_rsp();
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice_rsp != 4);

    return 0;
}