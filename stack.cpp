#include <iostream>
#include <string>
#include <cctype>
#include <cmath>
using namespace std;

// LINKED LIST STACK

struct Node {
    char data;
    Node* next;
};

void push(Node*& top, char value) {
    Node* temp = new Node;
    temp->data = value;
    temp->next = top;
    top = temp;
}

char pop(Node*& top) {
    Node* temp = top;
    char value = temp->data;

    top = top->next;
    delete temp;

    return value;
}


// 1. STRING REVERSING AND PALINDROME
// Using array stack

void reverse_palindrome() {
    string str, reversed = "";
    char st[100];
    int top = -1;

    cout << "Enter a string: ";
    getline(cin >> ws, str);

    if (str.length() > 100) {
        cout << "String too long\n";
        return;
    }

    // Push every character
    for (int i = 0; i < str.length(); i++) {
        st[++top] = str[i];
    }

    // Pop every character
    while (top != -1) {
        reversed += st[top--];
    }

    cout << "Reversed: " << reversed << endl;

    if (str == reversed)
        cout << "Palindrome\n";
    else
        cout << "Not palindrome\n";
}


// 2. DECIMAL TO BINARY
// Using linked list stack

void decimal_binary() {
    Node* top = NULL;
    int n;

    cout << "Enter decimal number: ";
    cin >> n;

    if (n < 0) {
        cout << "Enter a nonnegative number\n";
        return;
    }

    do {
        push(top, '0' + n % 2);
        n = n / 2;
    } while (n != 0);

    cout << "Binary: ";

    while (top != NULL) {
        cout << pop(top);
    }

    cout << endl;
}


// 3. POSTFIX EVALUATION
// Using array stack

void evaluate_postfix() {
    int st[100];
    int top = -1;
    string exp;

    cout << "Enter postfix expression: ";
    getline(cin >> ws, exp);

    if (exp.length() > 100) {
        cout << "Expression too long\n";
        return;
    }

    for (int i = 0; i < exp.length(); i++) {

        char ch = exp[i];

        if (ch == ' ')
            continue;

        if (isdigit(ch)) {
            st[++top] = ch - '0';
        }
        else {
            if (top < 1) {
                cout << "Invalid expression\n";
                return;
            }

            int b = st[top--];
            int a = st[top--];
            int result;

            switch (ch) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;

                case '/':
                    if (b == 0) {
                        cout << "Division by zero\n";
                        return;
                    }
                    result = a / b;
                    break;

                case '^': result = pow(a, b); break;

                default:
                    cout << "Invalid operator\n";
                    return;
            }

            st[++top] = result;
        }
    }

    if (top == 0)
        cout << "Result: " << st[top] << endl;
    else
        cout << "Invalid expression\n";
}


// PRECEDENCE FUNCTION

int precedence(char ch) {
    if (ch == '^')
        return 3;

    if (ch == '*' || ch == '/')
        return 2;

    if (ch == '+' || ch == '-')
        return 1;

    return 0;
}


// 4. INFIX TO POSTFIX
// Using linked list stack

void infix_postfix() {
    Node* top = NULL;
    string infix, postfix = "";

    cout << "Enter infix expression: ";
    getline(cin >> ws, infix);

    for (int i = 0; i < infix.length(); i++) {

        char ch = infix[i];

        if (ch == ' ')
            continue;

        // Operand
        if (isalnum(ch)) {
            postfix += ch;
        }

        // Opening parenthesis
        else if (ch == '(') {
            push(top, ch);
        }

        // Closing parenthesis
        else if (ch == ')') {

            while (top != NULL && top->data != '(') {
                postfix += pop(top);
            }

            if (top == NULL) {
                cout << "Invalid parentheses\n";
                return;
            }

            pop(top);  // Remove '('
        }

        // Operator
        else if (precedence(ch) > 0) {

            while (top != NULL &&
                   top->data != '(' &&
                   (precedence(top->data) > precedence(ch) ||
                   (precedence(top->data) == precedence(ch)
                   && ch != '^'))) {

                postfix += pop(top);
            }

            push(top, ch);
        }
        else {
            while (top != NULL)
                pop(top);

            cout << "Invalid character\n";
            return;
        }
    }

    // Pop remaining operators
    while (top != NULL) {
        if (top->data == '(') {
            while (top != NULL)
                pop(top);

            cout << "Invalid parentheses\n";
            return;
        }

        postfix += pop(top);
    }

    cout << "Postfix: " << postfix << endl;
}


// MAIN FUNCTION

int main() {
    int choice;

    do {
        cout << "\n===== APPLICATIONS OF STACK =====\n";
        cout << "1. String reversing and palindrome\n";
        cout << "2. Decimal to binary conversion\n";
        cout << "3. Postfix evaluation\n";
        cout << "4. Infix to postfix conversion\n";
        cout << "5. Exit\n";

        cout << "Enter choice: ";
        if (!(cin >> choice))
            return 0;

        switch (choice) {
            case 1: reverse_palindrome(); break;
            case 2: decimal_binary(); break;
            case 3: evaluate_postfix(); break;
            case 4: infix_postfix(); break;
            case 5: cout << "Exiting...\n"; break;

            default: cout << "Invalid choice\n";
        }

    } while (choice != 5);

    return 0;
}