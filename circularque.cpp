#include <iostream>
#include <string>
using namespace std;

// Larger numbers mean higher precedence.
int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void infixToPostfix() {
    string infix;
    string postfix = "";
    string operators = "";
    cout << "Enter an infix expression (single-letter or single-digit operands): ";
    getline(cin >> ws, infix);

    for (int i = 0; i < static_cast<int>(infix.length()); i++) {
        char ch = infix[i];
        if (ch == ' ') continue;
        if ((ch >= 'a' && ch <= 'z') ||
            (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9')) {
            postfix += ch;
            postfix += ' ';
        } else if (ch == '(') {
            operators += ch;
        } else if (ch == ')') {
            while (operators.length() > 0) {
                if (operators.back() == '(') {
                    break;
                }
                postfix += operators.back();
                postfix += ' ';
                operators.pop_back();
            }
            if (operators.empty()) {
                cout << "Mismatched parentheses.\n";
                return;
            }
            operators.pop_back();
        } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^') {
            while (operators.length() > 0) {
                if (operators.back() == '(') {
                    break;
                }
                if (precedence(operators.back()) < precedence(ch)) {
                    break;
                }
                if (precedence(operators.back()) == precedence(ch) && ch == '^') {
                    break;
                }
                postfix += operators.back();
                postfix += ' ';
                operators.pop_back();
            }
            operators += ch;
        } else {
            cout << "Invalid character: " << ch << '\n';
            return;
        }
    }
    while (!operators.empty()) {
        if (operators.back() == '(') {
            cout << "Mismatched parentheses.\n";
            return;
        }
        postfix += operators.back();
        postfix += ' ';
        operators.pop_back();
    }
    cout << "Postfix: " << postfix << '\n';
}

// Circular queue implemented with a fixed-size array.
class CircularQueue {
    static const int SIZE = 5;
    int items[SIZE], front = 0, count = 0;
public:
    void enqueue(int value) {
        if (count == SIZE) { cout << "Queue is full.\n"; return; }
        int rear = (front + count) % SIZE;
        items[rear] = value;
        count++;
    }
    void dequeue() {
        if (count == 0) { cout << "Queue is empty.\n"; return; }
        cout << "Removed: " << items[front] << '\n';
        front = (front + 1) % SIZE;
        count--;
    }
    void display() {
        if (count == 0) { cout << "Queue is empty.\n"; return; }
        cout << "Front to rear: ";
        for (int i = 0; i < count; i++) cout << items[(front + i) % SIZE] << ' ';
        cout << '\n';
    }
};

int main() {
    CircularQueue queue;
    
    int choice, operation, value;
    do {
        cout << "\n1. Infix to postfix\n2. Circular queue\n"
             << "3. Exit\nChoice: ";
        if (!(cin >> choice)) return 0;
        if (choice == 1) infixToPostfix();
        else if (choice == 2) {
            do {
                cout << "\n1. Enqueue  2. Dequeue  3. Display  4. Back\nChoice: ";
                if (!(cin >> operation)) return 0;
                if (operation == 1) { cout << "Value: "; if (!(cin >> value)) return 0; queue.enqueue(value); }
                else if (operation == 2) queue.dequeue();
                else if (operation == 3) queue.display();
                else if (operation != 4) cout << "Invalid choice.\n";
            } while (operation != 4);
        } else if (choice != 3) cout << "Invalid choice.\n";
    } while (choice != 3);
    cout << "Goodbye!\n";
    return 0;
}
