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
