#  Assignment 6: Searching for a Student in an Array  

---

## Title  
**Identification of a Student using Searching Method in C++ (Array of Objects)**  

---

## Aim  
Write a program to **identify a student of S.Y. division X whose name is "XYZ" and roll number is 17** from a given list of students using an **array of objects** and **linear search**.  

---

## Theory  

- **Searching** is the process of locating a specific element or record within a dataset.  
- **Linear search** examines each element sequentially until the target is found or the list ends.  
 Each student is represented as an object containing attributes: name, roll number, year, and division.  
- **An array of objects** stores all student records together, making data management simpler and more organized.  
- **Linear search** is suitable here because the student list may be unsorted or small in size.  
 The program checks each student’s details against the required criteria: name "XYZ", roll 17, year "S.Y.", and division 'X'.  
 If a match is found, the program displays the student’s details and stops further searching.  
 If no match exists, the program displays a message indicating the student was not found.  
 Using objects improves readability, reduces complexity, and avoids the need for multiple parallel arrays.  
 This approach demonstrates basic concepts of object-oriented programming and sequential searching in C++.


---

## Algorithm  
1. Create a `Student` structure with name, roll number, year, and division.  
2. Declare an array of `Student` objects of size `n`.  
3. Input student details for each object.  
4. Initialize a flag `found = false`.  
5. Loop through the array:  
   - If a student matches name `"XYZ"`, roll `17`, year `"S.Y."`, and division `'X'` → set `found = true` and display details.  
6. If `found` is false after the loop, display "Student not found."  

---

## Code  

```cpp
#include <iostream>
#include <string>
#include <algorithm> // for transform and remove
using namespace std;

struct Student {
    string name;
    int roll;
    string year;
    char div;
};

// Helper function to convert string to uppercase
string toUpper(string str) {
    transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

// Helper function to trim leading and trailing spaces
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

    Student students_rsp[n_rsp]; // Array of objects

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


```
## Sample Output

**Input:**

Enter number of students: 3  

Enter details of student 1:  
Name: pqr  
Roll No: 55  
Year (S.Y./T.Y./B.Tech): b.tech  
Division (A/B/C/X/etc.): a  

Enter details of student 2:  
Name: xyz  
Roll No: 17  
Year (S.Y./T.Y./B.Tech): s.y.  
Division (A/B/C/X/etc.): x  

Enter details of student 3:  
Name: lmn  
Roll No: 66  
Year (S.Y./T.Y./B.Tech): t.y.  
Division (A/B/C/X/etc.): c  

---

**Student Found:**

| Name | Roll No | Year | Division |
|------|---------|------|----------|
| XYZ  | 17      | S.Y. | X        |

---

**Observation:**  

The student with Roll No 17 was successfully found.

