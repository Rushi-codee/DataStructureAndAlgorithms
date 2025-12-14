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