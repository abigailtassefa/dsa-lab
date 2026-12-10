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
            while (!operators.empty() && operators.back() != '(') {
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
            while (!operators.empty() && operators.back() != '(' &&
                   (precedence(operators.back()) > precedence(ch) ||
                    (precedence(operators.back()) == precedence(ch) && ch != '^'))) {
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

// Deque implemented with a doubly linked list.
class Deque {
    struct Node {
        int data;
        Node *prev, *next;
        Node(int value) : data(value), prev(nullptr), next(nullptr) {}
    };
    Node *front = nullptr, *rear = nullptr;
public:
    void insertFront(int value) {
        Node* node = new Node(value);
        node->next = front;
        if (front) front->prev = node;
        else rear = node;
        front = node;
    }
    void insertRear(int value) {
        Node* node = new Node(value);
        node->prev = rear;
        if (rear) rear->next = node;
        else front = node;
        rear = node;
    }
    void deleteFront() {
        if (!front) { cout << "Deque is empty.\n"; return; }
        Node* old = front;
        cout << "Removed: " << old->data << '\n';
        front = front->next;
        if (front) front->prev = nullptr;
        else rear = nullptr;
        delete old;
    }
    void deleteRear() {
        if (!rear) { cout << "Deque is empty.\n"; return; }
        Node* old = rear;
        cout << "Removed: " << old->data << '\n';
        rear = rear->prev;
        if (rear) rear->next = nullptr;
        else front = nullptr;
        delete old;
    }
    void display() {
        if (!front) { cout << "Deque is empty.\n"; return; }
        cout << "Front to rear: ";
        for (Node* current = front; current; current = current->next) cout << current->data << ' ';
        cout << '\n';
    }
    ~Deque() {
        while (front) { Node* old = front; front = front->next; delete old; }
    }
};

// Priority queue implemented with a singly linked list.
class PriorityQueue {
    struct Node {
        string name;
        int age;
        Node* next;
        Node(string n, int a) : name(n), age(a), next(nullptr) {}
    };
    Node* head = nullptr;
public:
    void enqueue(string name, int age) {
        Node* node = new Node(name, age);
        if (!head || age > head->age) {
            node->next = head;
            head = node;
        } else {
            Node* current = head;
            // Equal ages stay in their arrival order.
            while (current->next && current->next->age >= age) current = current->next;
            node->next = current->next;
            current->next = node;
        }
    }
    void dequeue() {
        if (!head) { cout << "Priority queue is empty.\n"; return; }
        Node* old = head;
        cout << "Removed: " << old->name << " (age " << old->age << ")\n";
        head = head->next;
        delete old;
    }
    void display() {
        if (!head) { cout << "Priority queue is empty.\n"; return; }
        for (Node* current = head; current; current = current->next)
            cout << current->name << " (age " << current->age << ")\n";
    }
    ~PriorityQueue() {
        while (head) { Node* old = head; head = head->next; delete old; }
    }
};

int main() {
    CircularQueue queue;
    Deque deque;
    PriorityQueue priority;
    int choice, operation, value;
    do {
        cout << "\n1. Infix to postfix\n2. Circular queue\n3. Double ended queue\n"
             << "4. Priority queue\n5. Exit\nChoice: ";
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
        } else if (choice == 3) {
            do {
                cout << "\n1. Insert front  2. Insert rear  3. Delete front  4. Delete rear  5. Display  6. Back\nChoice: ";
                if (!(cin >> operation)) return 0;
                if (operation == 1 || operation == 2) {
                    cout << "Value: "; if (!(cin >> value)) return 0;
                    if (operation == 1) deque.insertFront(value); else deque.insertRear(value);
                } else if (operation == 3) deque.deleteFront();
                else if (operation == 4) deque.deleteRear();
                else if (operation == 5) deque.display();
                else if (operation != 6) cout << "Invalid choice.\n";
            } while (operation != 6);
        } else if (choice == 4) {
            do {
                cout << "\n1. Enqueue  2. Dequeue  3. Display  4. Back\nChoice: ";
                if (!(cin >> operation)) return 0;
                if (operation == 1) {
                    string name; int age;
                    cout << "Name: "; getline(cin >> ws, name);
                    cout << "Age: "; if (!(cin >> age)) return 0;
                    if (age < 0) cout << "Age cannot be negative.\n";
                    else priority.enqueue(name, age);
                } else if (operation == 2) priority.dequeue();
                else if (operation == 3) priority.display();
                else if (operation != 4) cout << "Invalid choice.\n";
            } while (operation != 4);
        } else if (choice != 5) cout << "Invalid choice.\n";
    } while (choice != 5);
    cout << "Goodbye!\n";
    return 0;
}
