
#include <iostream>
#include <string>
using namespace std;

// Each node stores one student's information
struct Student {
    string name;
    int ID;
    Student* next;
};

// 1. INSERT AT BEGINNING
void add_Student_to_beginning(string name, int ID, Student*& head) {
    Student* temp = new Student{name, ID, nullptr};

    temp->next = head;
    head = temp;
}

// 2. INSERT AT END
void add_Student_to_end(string name, int ID, Student*& head) {
    Student* temp = new Student{name, ID, nullptr};

    if (head == nullptr) {
        head = temp;
        return;
    }

    Student* current = head;

    while (current->next != nullptr) {
        current = current->next;
    }

    current->next = temp;
}

// 3. INSERT AT SPECIFIC POSITION (1-based)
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

    Student* temp = new Student{name, ID, nullptr};

    temp->next = current->next;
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

// 5. DISPLAY BACKWARD (using recursion)
void printListBackwards(Student* current) {
    if (current == nullptr) {
        return;
    }

    printListBackwards(current->next);

    cout << current->name << " - " << current->ID << endl;
}

// MAIN FUNCTION
int main() {
    Student* head = nullptr;
    int choice;

    do {
        cout << "\n===== STUDENT LINKED LIST =====\n";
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
                cout << "Added at beginning.\n";
            }
            else if (choice == 2) {
                add_Student_to_end(name, ID, head);
                cout << "Added at end.\n";
            }
            else {
                int position;
                cout << "Enter position (starting from 1): ";
                cin >> position;

                if (add_Student_at_position(name, ID, head, position)) {
                    cout << "Student inserted.\n";
                }
                else {
                    cout << "Invalid position.\n";
                }
            }
        }
        else if (choice == 4) {
            cout << "\nForward list:\n";
            printList(head);
        }
        else if (choice == 5) {
            cout << "\nBackward list:\n";
            if (head == nullptr) {
                cout << "List is empty.\n";
            }
            else {
                printListBackwards(head);
            }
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
