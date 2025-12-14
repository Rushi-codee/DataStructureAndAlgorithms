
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
