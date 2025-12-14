# Assignment 1: Basic String Operations in C++  

---

## Title  
Implementation of Basic String Operations (Length, Copy, Reverse, Concatenation) using Character Arrays without Built-in String Library Functions  

---

## Aim  
Implement basic string operations such as **length calculation, copy, reverse, and concatenation** using character single dimensional arrays without using built-in string library functions.  

---

## Theory  

In C++, strings can be represented as a one-dimensional array of characters ending with the null character `'\0'`.  
Library functions like `strlen`, `strcpy`, `strcat`, and `strrev` simplify string handling, but here we implement them manually.  
- **Length:** Count characters until `'\0'`.  
- **Copy:** Transfer characters from one array to another.  
- **Reverse:** Swap characters from both ends of the string.  
- **Concatenation:** Append the second string after the first.  
This helps us understand memory-level string handling and strengthens programming logic.  

---

## Algorithm  

1. Start the program.  
2. Input two strings from the user.  
3. Calculate the length of each string by traversing until `'\0'`.  
4. Copy the first string into another string using a loop.  
5. Reverse the first string by swapping characters from both ends.  
6. Concatenate the second string at the end of the first string.  
7. Print the result of each operation.  
8. Stop the program.  

---

## Code

```cpp
#include <iostream>
using namespace std;

int strLength_rsp(const char str_rsp[]) {
    int count_rsp = 0;
    while (str_rsp[count_rsp] != '\0') {
        count_rsp++;
    }
    return count_rsp;
}


void strCopy_rsp(char dest_rsp[], const char src_rsp[]) {
    int i_rsp = 0;
    while (src_rsp[i_rsp] != '\0') {
        dest_rsp[i_rsp] = src_rsp[i_rsp];
        i_rsp++;
    }
    dest_rsp[i_rsp] = '\0';
}


void strReverse_rsp(char str_rsp[]) {
    int len_rsp = strLength_rsp(str_rsp);
    for (int i_rsp = 0; i_rsp < len_rsp / 2; i_rsp++) {
        char temp_rsp = str_rsp[i_rsp];
        str_rsp[i_rsp] = str_rsp[len_rsp - i_rsp - 1];
        str_rsp[len_rsp - i_rsp - 1] = temp_rsp;
    }
}


void strConcat_rsp(char str1_rsp[], const char str2_rsp[]) {
    int len1_rsp = strLength_rsp(str1_rsp);
    int i_rsp = 0;
    while (str2_rsp[i_rsp] != '\0') {
        str1_rsp[len1_rsp + i_rsp] = str2_rsp[i_rsp];
        i_rsp++;
    }
    str1_rsp[len1_rsp + i_rsp] = '\0';
}

int main() {
    char str1_rsp[100], str2_rsp[100], copyStr_rsp[100], concatStr_rsp[100];

    cout << "Enter first string: ";
    cin >> str1_rsp;
    cout << "Enter second string: ";
    cin >> str2_rsp;

    cout << "Length of first string: " << strLength_rsp(str1_rsp) << endl;
    cout << "Length of second string: " << strLength_rsp(str2_rsp) << endl;

    strCopy_rsp(copyStr_rsp, str1_rsp);
    cout << "Copy of first string: " << copyStr_rsp << endl;

    strReverse_rsp(str1_rsp);
    cout << "Reversed first string: " << str1_rsp << endl;

    strCopy_rsp(concatStr_rsp, copyStr_rsp);
    strConcat_rsp(concatStr_rsp, str2_rsp);
    cout << "Concatenated string: " << concatStr_rsp << endl;

    return 0;
}
```

---

## Sample Output  

*Input:*  

Enter first string: Data  
Enter second string: Structures  

*Output:*  

Length of first string: 4  
Length of second string: 10  
Copy of first string: Data  
Reversed first string: ataD  
Concatenated string : DataStructures  

## Observation  

The program successfully demonstrates the implementation of basic string operations such as length calculation, copy, reverse, and concatenation using character arrays without relying on built-in library functions. Each operation is performed using loops and direct character manipulation, providing a clear understanding of how strings are stored and processed in memory. The output verifies that all operations work correctly, fulfilling the objective of manually handling string operations in C++.  
