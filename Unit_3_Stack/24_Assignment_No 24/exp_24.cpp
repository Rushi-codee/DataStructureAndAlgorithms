#include <iostream>
#include <stack>
#include <string>
using namespace std;

bool isMatchingPair_rsp(char open_rsp, char close_rsp) {
    return (open_rsp == '(' && close_rsp == ')') ||
           (open_rsp == '{' && close_rsp == '}') ||
           (open_rsp == '[' && close_rsp == ']');
}

bool isBalanced_rsp(const string& expr_rsp) {
    stack<char> stk_rsp;
    for (char ch_rsp : expr_rsp) {
        if (ch_rsp == '(' || ch_rsp == '{' || ch_rsp == '[') {
            stk_rsp.push(ch_rsp);
        } 
        else if (ch_rsp == ')' || ch_rsp == '}' || ch_rsp == ']') {
            if (stk_rsp.empty() || !isMatchingPair_rsp(stk_rsp.top(), ch_rsp))
                return false;
            stk_rsp.pop();
        }
    }
    return stk_rsp.empty();
}

int main() {
    string expr_rsp;
    cout << "Enter a string containing parentheses: ";
    cin >> expr_rsp;

    if (isBalanced_rsp(expr_rsp))
        cout << "The parentheses are balanced." << endl;
    else
        cout << "The parentheses are NOT balanced." << endl;

    return 0;
}