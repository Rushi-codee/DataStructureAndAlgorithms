#include <iostream>
#include <stack>
#include <string>
#include <cctype>  
using namespace std;

int evaluatePostfix_rsp(const string& expr_rsp) {
    stack<int> stk_rsp;

    for (char ch_rsp : expr_rsp) {
        if (isdigit(ch_rsp)) {
            stk_rsp.push(ch_rsp - '0'); 
        } 
        else {
            int val2_rsp = stk_rsp.top(); stk_rsp.pop();
            int val1_rsp = stk_rsp.top(); stk_rsp.pop();

            switch (ch_rsp) {
                case '+': stk_rsp.push(val1_rsp + val2_rsp); break;
                case '-': stk_rsp.push(val1_rsp - val2_rsp); break;
                case '*': stk_rsp.push(val1_rsp * val2_rsp); break;
                case '/': 
                    if (val2_rsp == 0) {
                        cout << "Error: Division by zero!" << endl;
                        return 0;
                    }
                    stk_rsp.push(val1_rsp / val2_rsp); 
                    break;
                default: 
                    cout << "Invalid character in expression!" << endl;
                    return 0;
            }
        }
    }

    return stk_rsp.top();
}

int main() {
    string expr_rsp;
    cout << "Enter a postfix expression: ";
    cin >> expr_rsp;

    int result_rsp = evaluatePostfix_rsp(expr_rsp);
    cout << "Result: " << result_rsp << endl;

    return 0;
}