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
