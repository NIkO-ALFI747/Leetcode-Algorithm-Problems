#include <iostream>
#include <vector>
#include <string>

using namespace std;

int evalRPN(vector<string>& tokens) {
    vector<int> stack(tokens.size());
    int top = -1;
    for (const auto& token : tokens) {
        if (isdigit(token[0]) || (token[0] == '-' && token.size() > 1 && isdigit(token[1]))) {
            stack[++top] = stoi(token);
        }
        else {
            int operand2 = stack[top--];
            int operand1 = stack[top--];
            if (token == "+") {
                stack[++top] = operand1 + operand2;
            }
            else if (token == "-") {
                stack[++top] = operand1 - operand2;
            }
            else if (token == "*") {
                stack[++top] = operand1 * operand2;
            }
            else {
                stack[++top] = operand1 / operand2;
            }
        }
    }
    return stack[top];
}

int main() {
    vector<string> tokens = { "2", "1", "+", "3", "*" };
    cout << evalRPN(tokens) << endl;
    tokens = { "4", "13", "5", "/", "+" };
    cout << evalRPN(tokens) << endl;
    return 0;
}