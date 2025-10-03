#include <iostream>
#include <stack>
#include <cctype>   // isdigit
#include <sstream>  // stringstream
#include <cmath>    // pow

using namespace std;

// Function to return precedence of operators
int precedence(char op) {
    if(op == '+' || op == '-') return 1;
    if(op == '*' || op == '/') return 2;
    if(op == '^') return 3; // exponent
    return 0;
}

// Function to convert infix expression to postfix
string infixToPostfix(string infix) {
    stack<char> st;
    string postfix = "";

    for(char c : infix) {
        if(isspace(c)) continue; // ignore spaces

        if(isdigit(c)) {
            postfix += c;
            postfix += ' '; // space to separate numbers
        }
        else if(c == '(') {
            st.push(c);
        }
        else if(c == ')') {
            while(!st.empty() && st.top() != '(') {
                postfix += st.top();
                postfix += ' ';
                st.pop();
            }
            st.pop(); // remove '('
        }
        else { // operator
            while(!st.empty() && precedence(st.top()) >= precedence(c)) {
                postfix += st.top();
                postfix += ' ';
                st.pop();
            }
            st.push(c);
        }
    }

    while(!st.empty()) {
        postfix += st.top();
        postfix += ' ';
        st.pop();
    }

    return postfix;
}

// Function to evaluate postfix expression
int evaluatePostfix(string postfix) {
    stack<int> st;
    stringstream ss(postfix);
    string token;

    while(ss >> token) {
        if(isdigit(token[0])) {
            st.push(stoi(token));
        }
        else { // operator
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();
            switch(token[0]) {
                case '+': st.push(a + b); break;
                case '-': st.push(a - b); break;
                case '*': st.push(a * b); break;
                case '/': st.push(a / b); break;
                case '^': st.push(pow(a, b)); break;
            }
        }
    }
    return st.top();
}

// Driver code
int main() {
    string infix;
    cout << "Enter an infix expression (e.g. (3+5)*2): ";
    getline(cin, infix);

    string postfix = infixToPostfix(infix);
    cout << "Postfix: " << postfix << endl;

    int result = evaluatePostfix(postfix);
    cout << "Result: " << result << endl;

    return 0;
}
