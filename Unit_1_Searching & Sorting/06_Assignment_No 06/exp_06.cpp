#include <iostream>
#include <string>
#include <algorithm> 
using namespace std;

struct Student {
    string name;
    int roll;
    string year;
    char div;
};


string toUpper(string str) {
    transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}


string trim(const string &s) {
    size_t start = s.find_first_not_of(" \t\n\r");
    size_t end = s.find_last_not_of(" \t\n\r");
    return (start == string::npos) ? "" : s.substr(start, end - start + 1);
}

int main() {
    int n_rsp;
    cout << "Enter number of students: ";
    cin >> n_rsp;
    cin.ignore();

    Student students_rsp[n_rsp];

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << "\nEnter details of student " << i_rsp + 1 << ":\n";
        cout << "Name: ";
        getline(cin, students_rsp[i_rsp].name);
        students_rsp[i_rsp].name = toUpper(trim(students_rsp[i_rsp].name));

        cout << "Roll No: ";
        cin >> students_rsp[i_rsp].roll;
        cin.ignore();

        cout << "Year (S.Y./T.Y./B.Tech): ";
        getline(cin, students_rsp[i_rsp].year);
        students_rsp[i_rsp].year = toUpper(trim(students_rsp[i_rsp].year));

        cout << "Division (A/B/C/X/etc.): ";
        cin >> students_rsp[i_rsp].div;
        students_rsp[i_rsp].div = toupper(students_rsp[i_rsp].div);
        cin.ignore();
    }

    bool found_rsp = false;
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        if (students_rsp[i_rsp].name == "XYZ" && students_rsp[i_rsp].roll == 17 &&
            students_rsp[i_rsp].year == "S.Y." && students_rsp[i_rsp].div == 'X') {
            found_rsp = true;
            cout << "\nStudent Found:\n";
            cout << "Name: " << students_rsp[i_rsp].name << endl;
            cout << "Roll No: " << students_rsp[i_rsp].roll << endl;
            cout << "Year: " << students_rsp[i_rsp].year << endl;
            cout << "Division: " << students_rsp[i_rsp].div << endl;
            break;
        }
    }

    if (!found_rsp)
        cout << "\nStudent not found.\n";

    return 0;
}
