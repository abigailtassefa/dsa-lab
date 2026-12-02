#include <iostream>
#include <string>
using namespace std;

struct customer {
    string name;
    int id;
    customer* next;
};


void insert_beginning(customer* &head, string name, int id) {

    customer* newNode = new customer;
    newNode->name = name;
    newNode->id = id;

    // If the list is empty
    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    customer* curr = head;

    // Find the last node
    while (curr->next != head) {
        curr = curr->next;
    }

    newNode->next = head;
    curr->next = newNode;
    head = newNode;
}

void insert_middle(customer* &head, string name,
                   int id, int pos) {

    if (head == NULL || pos <= 1) {
        cout << "Invalid middle position" << endl;
        return;
    }

    customer* curr = head;

    for (int i = 1; i < pos - 1; i++) {

        if (curr->next == head) {
            cout << "Invalid position" << endl;
            return;
        }

        curr = curr->next;
    }

    if (curr->next == head) {
        cout << "Invalid middle position" << endl;
        return;
    }

    customer* newNode = new customer;
    newNode->name = name;
    newNode->id = id;

    newNode->next = curr->next;
    curr->next = newNode;
}

void delete_last(customer* &head) {

    if (head == NULL) {
        cout << "List is empty" << endl;
        return;
    }

    // If there is only one node
    if (head->next == head) {
        delete head;
        head = NULL;
        return;
    }

    customer* curr = head;

    // Find the second-to-last node
    while (curr->next->next != head) {
        curr = curr->next;
    }

    customer* temp = curr->next;

    curr->next = head;

    delete temp;
}

void search(customer* head, int id) {

    if (head == NULL) {
        cout << "List is empty" << endl;
        return;
    }

    customer* curr = head;

    do {

        if (curr->id == id) {
            cout << "Customer found!" << endl;
            cout << "Name: " << curr->name << endl;
            cout << "ID: " << curr->id << endl;
            return;
        }

        curr = curr->next;

    } while (curr != head);

    cout << "Customer not found" << endl;
}

void display_backward(customer* curr, customer* head) {

    if (curr == NULL) {
        return;
    }

    if (curr->next != head) {
        display_backward(curr->next, head);
    }

    cout << "Name: " << curr->name
         << ", ID: " << curr->id << endl;
}

void display_forward(customer* head) {

    if (head == NULL) {
        cout << "Linked list is empty" << endl;
        return;
    }

    customer* curr = head;

    cout << "\nCurrent Linked List:\n";

    do {
        cout << "[" << curr->name << ", "
             << curr->id << "] -> ";

        curr = curr->next;

    } while (curr != head);

    cout << "HEAD" << endl;
}

int main() {

    customer* head = NULL;

    int choice, id, pos;
    string name;

    do {

        cout << "\n--- CUSTOMER MANAGEMENT ---" << endl;
        cout << "1. Insert at beginning" << endl;
        cout << "2. Insert in the middle" << endl;
        cout << "3. Delete from last" << endl;
        cout << "4. Search customer" << endl;
        cout << "5. Display backward" << endl;
        cout<< "6. Display forward" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "Enter name: ";
                getline(cin >> ws, name);

                cout << "Enter ID: ";
                cin >> id;

                insert_beginning(head, name, id);
                break;

            case 2:
                cout << "Enter name: ";
                getline(cin >> ws, name);

                cout << "Enter ID: ";
                cin >> id;

                cout << "Enter position: ";
                cin >> pos;

                insert_middle(head, name, id, pos);
                break;

            case 3:
                delete_last(head);
                break;

            case 4:
                cout << "Enter customer ID: ";
                cin >> id;

                search(head, id);
                break;

            case 5:
                if (head == NULL) {
                    cout << "List is empty" << endl;
                }
                else {
                    cout << "\nBackward display:\n";
                    display_backward(head, head);
                }
                break;

            case 6:
                 if (head == NULL) {
                      cout << "List is empty" << endl;
                      }
                else {
                     cout << "\nBackward forward:\n";
                     display_forward(head);
                     }
                    break;


            case 0:
                cout << "Exiting..." << endl;
                break;

            default:
                cout << "Invalid choice" << endl;
        }

        // Display the entire list after every operation
        if (choice >= 1 && choice <= 6) {
            display_forward(head);
        }

    } while (choice != 0);

    // Free allocated memory
    while (head != NULL) {
        delete_last(head);
    }

    return 0;
}