#include <iostream>
#include <stack>
#include <algorithm>
#include <cctype>
using namespace std;

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

bool rightAssociative(char op) {
    return op == '^';
}

string infixToPostfix(string expression) {
    stack<char> st;
    string result;

    for (char ch : expression) {
        if (isalnum(ch)) result += ch;
        else if (ch == '(') st.push(ch);
        else if (ch == ')') {
            while (!st.empty() && st.top() != '(') {
                result += st.top();
                st.pop();
            }
            if (!st.empty()) st.pop();
        } else {
            while (!st.empty() && st.top() != '(' &&
                   (precedence(st.top()) > precedence(ch) ||
                    (precedence(st.top()) == precedence(ch) &&
                     !rightAssociative(ch)))) {
                result += st.top();
                st.pop();
            }
            st.push(ch);
        }
    }

    while (!st.empty()) {
        result += st.top();
        st.pop();
    }
    return result;
}

string infixToPrefix(string expression) {
    reverse(expression.begin(), expression.end());
    for (char& ch : expression) {
        if (ch == '(') ch = ')';
        else if (ch == ')') ch = '(';
    }
    string postfix = infixToPostfix(expression);
    reverse(postfix.begin(), postfix.end());
    return postfix;
}

int evaluatePostfix(string expression) {
    stack<int> st;
    for (char ch : expression) {
        if (isdigit(ch)) st.push(ch - '0');
        else {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();
            if (ch == '+') st.push(a + b);
            else if (ch == '-') st.push(a - b);
            else if (ch == '*') st.push(a * b);
            else if (ch == '/') st.push(a / b);
            else if (ch == '^') {
                int result = 1;
                while (b--) result *= a;
                st.push(result);
            }
        }
    }
    return st.top();
}

int evaluatePrefix(string expression) {
    reverse(expression.begin(), expression.end());
    stack<int> st;

    for (char ch : expression) {
        if (isdigit(ch)) st.push(ch - '0');
        else {
            int a = st.top(); st.pop();
            int b = st.top(); st.pop();
            if (ch == '+') st.push(a + b);
            else if (ch == '-') st.push(a - b);
            else if (ch == '*') st.push(a * b);
            else if (ch == '/') st.push(a / b);
            else if (ch == '^') {
                int result = 1;
                while (b--) result *= a;
                st.push(result);
            }
        }
    }
    return st.top();
}

int main() {
    string expression;
    cout << "Enter infix expression: ";
    cin >> expression;

    string postfix = infixToPostfix(expression);
    string prefix = infixToPrefix(expression);

    cout << "Postfix: " << postfix << '\n';
    cout << "Prefix: " << prefix << '\n';
    cout << "Postfix value: " << evaluatePostfix(postfix) << '\n';
    cout << "Prefix value: " << evaluatePrefix(prefix) << '\n';
}
