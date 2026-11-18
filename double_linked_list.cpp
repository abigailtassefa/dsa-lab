
#include <iostream>
#include <string>
using namespace std;

// DOUBLY LINKED LIST NODE
struct Student {
    string name;
    int ID;
    Student* next;
    Student* prev;
};

// 1. INSERT AT BEGINNING
void add_Student_to_beginning(string name, int ID, Student*& head) {
    Student* temp = new Student{name, ID, nullptr, nullptr};

    temp->next = head;

    if (head != nullptr) {
        head->prev = temp;
    }

    head = temp;
}

// 2. INSERT AT END
void add_Student_to_end(string name, int ID, Student*& head) {
    Student* temp = new Student{name, ID, nullptr, nullptr};

    if (head == nullptr) {
        head = temp;
        return;
    }

    Student* current = head;

    while (current->next != nullptr) {
        current = current->next;
    }

    current->next = temp;
    temp->prev = current;
}

// 3. INSERT AT SPECIFIC POSITION
bool add_Student_at_position(string name, int ID,
                             Student*& head, int position) {

    if (position < 1) {
        return false;
    }

    if (position == 1) {
        add_Student_to_beginning(name, ID, head);
        return true;
    }

    Student* current = head;

    for (int i = 1; i < position - 1 && current != nullptr; i++) {
        current = current->next;
    }

    if (current == nullptr) {
        return false;
    }

    Student* temp = new Student{name, ID, nullptr, nullptr};

    temp->next = current->next;
    temp->prev = current;

    if (current->next != nullptr) {
        current->next->prev = temp;
    }

    current->next = temp;

    return true;
}

// 4. DISPLAY FORWARD
void printList(Student* head) {
    Student* current = head;

    if (current == nullptr) {
        cout << "List is empty.\n";
        return;
    }

    while (current != nullptr) {
        cout << current->name << " - " << current->ID << endl;
        current = current->next;
    }
}

// 5. DISPLAY BACKWARD
void printListBackwards(Student* head) {
    if (head == nullptr) {
        cout << "List is empty.\n";
        return;
    }

    Student* current = head;

    // Move to the last node
    while (current->next != nullptr) {
        current = current->next;
    }

    // Travel backward using prev
    while (current != nullptr) {
        cout << current->name << " - " << current->ID << endl;
        current = current->prev;
    }
}

// MAIN MENU
int main() {
    Student* head = nullptr;
    int choice;

    do {
        cout << "\n===== DOUBLY LINKED LIST =====\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Insert at end\n";
        cout << "3. Insert at position\n";
        cout << "4. Display forward\n";
        cout << "5. Display backward\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice >= 1 && choice <= 3) {
            string name;
            int ID;

            cout << "Enter student name: ";
            getline(cin >> ws, name);

            cout << "Enter student ID: ";
            cin >> ID;

            if (choice == 1) {
                add_Student_to_beginning(name, ID, head);
                cout << "Inserted at beginning.\n";
            }
            else if (choice == 2) {
                add_Student_to_end(name, ID, head);
                cout << "Inserted at end.\n";
            }
            else {
                int position;

                cout << "Enter position: ";
                cin >> position;

                if (add_Student_at_position(name, ID, head, position)) {
                    cout << "Inserted successfully.\n";
                }
                else {
                    cout << "Invalid position.\n";
                }
            }
        }
        else if (choice == 4) {
            cout << "\nForward display:\n";
            printList(head);
        }
        else if (choice == 5) {
            cout << "\nBackward display:\n";
            printListBackwards(head);
        }
        else if (choice != 6) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 6);

    // Free allocated memory
    while (head != nullptr) {
        Student* next = head->next;
        delete head;
        head = next;
    }

    return 0;
}
