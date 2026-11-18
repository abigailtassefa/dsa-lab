/* double linked list with employee node that has name and salary 
Insert in the beginning
display fwd
delete from the beginning
delete at the end
delete from any position 
*/
#include <iostream>
#include <String>

using namespace std;

struct employee{
    string name;
    float salary;
    employee *next;
    employee *prev;
};
employee *head=nullptr;

void insert_at_the_beginning(string name, float salary,employee*& head){
    employee *temp= new employee{name, salary, nullptr,nullptr};
           temp->next=head; //dan's next points to Abe

    if (head!=nullptr){
        head->prev = temp; //abe's prev points to dan
    }

    head=temp;

}

void display_forward(employee*& head){
    employee * current=head;
    while(current->next!=NULL){
        cout<<current->name<<" "<<current->salary;
        current=current->next;
    }
}

//The head should move to Abel. Abel should no longer point backward to Daniel. Finally, Daniel's memory must be freed.
void delete_from_the_beginning(employee*& head){
      if (head == nullptr) {
        cout << "List is empty.";
        return;
    }
    employee *temp= head;
    head=head->next; //head moves to the second node
    head->prev = nullptr; //the new head's previous pointer should be set to nullptr
    delete temp; //delete the old head node
}


void delete_at_the_end(employee*& head){
     if (head == nullptr) {
        cout << "List is empty.\n";
        return;
    }

    employee * current= head;
    while (current->next!=nullptr){
        current=current->next;
    }

    current->prev->next=nullptr; //the second last node's next pointer should be set to nullptr or abe's next pointer should be set to nullptr

    delete current;

}



void delete_from_any_position(employee*& head, int pos) {

    if (head == nullptr || pos < 1) {
        cout << "Invalid position or empty list.\n";
        return;
    }

    employee* current = head;
    int i = 1;

    // Find the node to delete
    while (i < pos && current != nullptr) {
        current = current->next;
        i++;
    }

    if (current == nullptr) {
        cout << "Position not found.\n";
        return;
    }

    // Connect previous node to next node
    //the to be deleted node's previous pointer should be set to the next node and the next node's previous pointer should be set to the previous node
    if (current->prev != nullptr) {
        current->prev->next = current->next; //Abel.next = Cami
    }
    else {
        head = current->next;
    }

    // Connect next node to previous node
    //the to be deleted node's next pointer should be set to the previous node and the previous node's next pointer should be set to the next node
    if (current->next != nullptr) {
        current->next->prev = current->prev; // Cami.prev = Abel
    }

    delete current;

    cout << "Employee deleted successfully.\n";
}

int main() {
    employee* head = nullptr;
    int choice;

    do {
        cout << "\n===== EMPLOYEE DOUBLY LINKED LIST =====\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Display forward\n";
        cout << "3. Delete from beginning\n";
        cout << "4. Delete from end\n";
        cout << "5. Delete at position\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string name;
            double salary;

            cout << "Enter employee name: ";
            getline(cin >> ws, name);

            cout << "Enter salary: ";
            cin >> salary;

            insert_at_the_beginning(name, salary, head);
            cout << "Employee inserted.\n";
        }
        else if (choice == 2) {
            display_forward(head);
        }
        else if (choice == 3) {
            delete_from_the_beginning(head);
        }
        else if (choice == 4) {
            delete_at_the_end(head);
        }
        else if (choice == 5) {
            int position;

            cout << "Enter position to delete: ";
            cin >> position;

            delete_from_any_position(head, position);
        }
        else if (choice != 6) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 6);

    // Free any remaining nodes
    while (head != nullptr) {
        employee* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}