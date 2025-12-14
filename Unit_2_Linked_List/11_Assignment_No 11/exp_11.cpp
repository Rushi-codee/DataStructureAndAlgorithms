#include <iostream>
#include <string>
using namespace std;

class Node_rsp {
public:
    int prn_rsp;
    string name_rsp;
    Node_rsp* next_rsp;

    Node_rsp(int prn_rsp, string name_rsp) {
        this->prn_rsp = prn_rsp;
        this->name_rsp = name_rsp;
        this->next_rsp = nullptr;
    }
};

class Club_rsp {
private:
    Node_rsp* head_rsp;

public:
    Club_rsp() { head_rsp = nullptr; }

   
    void addPresident_rsp(int prn_rsp, string name_rsp) {
        Node_rsp* newNode_rsp = new Node_rsp(prn_rsp, name_rsp);
        newNode_rsp->next_rsp = head_rsp;
        head_rsp = newNode_rsp;
    }

 
    void addSecretary_rsp(int prn_rsp, string name_rsp) {
        Node_rsp* newNode_rsp = new Node_rsp(prn_rsp, name_rsp);
        if (head_rsp == nullptr) {
            head_rsp = newNode_rsp;
            return;
        }
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp->next_rsp != nullptr)
            temp_rsp = temp_rsp->next_rsp;
        temp_rsp->next_rsp = newNode_rsp;
    }


    void addMember_rsp(int prn_rsp, string name_rsp) {
        Node_rsp* newNode_rsp = new Node_rsp(prn_rsp, name_rsp);
        if (head_rsp == nullptr) {
            head_rsp = newNode_rsp;
            return;
        }
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp->next_rsp != nullptr)
            temp_rsp = temp_rsp->next_rsp;
        temp_rsp->next_rsp = newNode_rsp;
    }

    
    void deleteMember_rsp(int prn_rsp) {
        if (head_rsp == nullptr)
            return;

        if (head_rsp->prn_rsp == prn_rsp) {
            Node_rsp* temp_rsp = head_rsp;
            head_rsp = head_rsp->next_rsp;
            delete temp_rsp;
            return;
        }

        Node_rsp* curr_rsp = head_rsp;
        while (curr_rsp->next_rsp != nullptr && curr_rsp->next_rsp->prn_rsp != prn_rsp)
            curr_rsp = curr_rsp->next_rsp;

        if (curr_rsp->next_rsp == nullptr)
            cout << "Member not found!" << endl;
        else {
            Node_rsp* temp_rsp = curr_rsp->next_rsp;
            curr_rsp->next_rsp = curr_rsp->next_rsp->next_rsp;
            delete temp_rsp;
        }
    }

   
    int countMembers_rsp() {
        int count_rsp = 0;
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp != nullptr) {
            count_rsp++;
            temp_rsp = temp_rsp->next_rsp;
        }
        return count_rsp;
    }

    void display_rsp() {
        Node_rsp* temp_rsp = head_rsp;
        cout << "\n--- Vertex Club Members ---\n";
        while (temp_rsp != nullptr) {
            cout << "PRN: " << temp_rsp->prn_rsp << " | Name: " << temp_rsp->name_rsp << endl;
            temp_rsp = temp_rsp->next_rsp;
        }
    }

   
    void searchMember_rsp(int prn_rsp) {
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp != nullptr) {
            if (temp_rsp->prn_rsp == prn_rsp) {
                cout << "Member Found: " << temp_rsp->name_rsp << " (PRN: " << temp_rsp->prn_rsp << ")" << endl;
                return;
            }
            temp_rsp = temp_rsp->next_rsp;
        }
        cout << "Member not found!" << endl;
    }

  
    void reverse_rsp() {
        Node_rsp* prev_rsp = nullptr;
        Node_rsp* curr_rsp = head_rsp;
        Node_rsp* next_rsp = nullptr;
        while (curr_rsp != nullptr) {
            next_rsp = curr_rsp->next_rsp;
            curr_rsp->next_rsp = prev_rsp;
            prev_rsp = curr_rsp;
            curr_rsp = next_rsp;
        }
        head_rsp = prev_rsp;
    }

 
    void sort_rsp() {
        if (head_rsp == nullptr) return;
        Node_rsp* i_rsp;
        Node_rsp* j_rsp;
        for (i_rsp = head_rsp; i_rsp != nullptr; i_rsp = i_rsp->next_rsp) {
            for (j_rsp = i_rsp->next_rsp; j_rsp != nullptr; j_rsp = j_rsp->next_rsp) {
                if (i_rsp->prn_rsp > j_rsp->prn_rsp) {
                    swap(i_rsp->prn_rsp, j_rsp->prn_rsp);
                    swap(i_rsp->name_rsp, j_rsp->name_rsp);
                }
            }
        }
    }


    void concatenate_rsp(Club_rsp& c2_rsp) {
        if (head_rsp == nullptr) {
            head_rsp = c2_rsp.head_rsp;
            return;
        }
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp->next_rsp != nullptr)
            temp_rsp = temp_rsp->next_rsp;
        temp_rsp->next_rsp = c2_rsp.head_rsp;
    }
};

int main() {
    Club_rsp divA_rsp, divB_rsp;
    divA_rsp.addPresident_rsp(101, "Rahul");
    divA_rsp.addMember_rsp(102, "Sneha");
    divA_rsp.addSecretary_rsp(103, "Amit");

    cout << "Division A Members:" << endl;
    divA_rsp.display_rsp();

    divB_rsp.addPresident_rsp(201, "Priya");
    divB_rsp.addMember_rsp(202, "Rohan");
    divB_rsp.addSecretary_rsp(203, "kavita");

    cout << "\nDivision B Members:" << endl;
    divB_rsp.display_rsp();

    cout << "\nAfter concatenation:\n";
    divA_rsp.concatenate_rsp(divB_rsp);
    divA_rsp.display_rsp();

    cout << "\nTotal Members: " << divA_rsp.countMembers_rsp() << endl;

    cout << "\nSearching PRN 102:\n";
    divA_rsp.searchMember_rsp(102);

    cout << "\nAfter Sorting by PRN:\n";
    divA_rsp.sort_rsp();
    divA_rsp.display_rsp();

    cout << "\nAfter Reversing the list:\n";
    divA_rsp.reverse_rsp();
    divA_rsp.display_rsp();

    return 0;
}
