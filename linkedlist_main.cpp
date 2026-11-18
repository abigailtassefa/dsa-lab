#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int id;
    Student* next;
};

void InsertBeg(Student*& head, string name, int id){
    Student* newNode = new Student{name,id,nullptr};

    newNode -> next = head;
    head = newNode;
}
void InsertEnd(Student*& head, string name, int id){
    Student* newNode = new Student{name, id, nullptr};

    if(head == nullptr){
        head = newNode;
        return;
    }

    Student* temp = head;

    while(temp->next != nullptr){
        temp = temp -> next;
    }

    temp->next = newNode;
}
bool InsertAtPosition(Student*& head, string name, int id, int position){

    if(position < 1){
        return false;
    }
    if(position == 1){
        InsertBeg(head,name,id);
        return true;
    }

    Student* temp = head;
    for(int i = 1; i < position -1 && temp != nullptr; i++){
        temp = temp -> next;    
    }
    if(temp == nullptr){
        return false;
    }  
    Student* newNode = new Student{name, id, nullptr};
    newNode -> next = temp -> next;
    temp -> next = newNode;

    return true;
}
void displayForward(Student* head) {
    Student* temp = head;

    while (temp != nullptr) {
        cout << temp->name << " " << temp->id << endl;
        temp = temp->next;
    }
}
void displayBackWard(Student* head) {
    if (head == nullptr) {
        return;
    }

    displayBackWard(head->next);

    cout << head->name << " " << head->id << endl;
}

void displayBackWardLoop(Student* head){
    if(head == nullptr){ 
        return;
    }
    Student* end = nullptr;

    while(head != end){
        Student* temp = head;
        while (temp -> next != end)
        {
            temp = temp -> next;
        }
        cout << temp->name << " " << temp->id << endl;

        end = temp;
    }
   
}

Student* Search(Student* head, int id){
    Student* temp = head;
    while (temp != nullptr)
    {
     if(temp -> id == id){
        return temp;
     }
    
     temp = temp -> next;
    }
    
    return nullptr;
}

void DeleteBeg(Student*& head){
    if(head == nullptr){
        cout<<"The list is empty"<<endl;
        return;
    }

    Student* temp = head;
    head = head -> next;

    delete temp;
}

void DeleteEnd(Student*& head){
    if(head == nullptr){
        cout<<"The list is empty"<<endl;
        return;
    }
    if(head -> next == nullptr){
        delete head;
        head = nullptr;
        return;
    }
    Student* temp = head;

    while(temp -> next -> next != nullptr){
        temp = temp -> next;
    }
    
    delete temp -> next;
    temp -> next = nullptr;
}

void DeleteAtPosition(Student*& head, int pos){
    if(head == nullptr || pos < 1){
        cout<<"Invalid or Empty list"<<endl;
        return;
    }
    if(pos == 1){
        DeleteBeg(head);
        return;
    }

    Student* temp = head;

    for(int i = 1; i < pos -1 && temp != nullptr; i++){
        temp = temp -> next;
    }

    if(temp == nullptr || temp->next == nullptr){
        cout<<"Out of bounds for the list"<<endl;
        return;
    }

    Student* nodeToDelete = temp -> next;
    temp -> next = nodeToDelete -> next;
    delete nodeToDelete;
}


int main() {
    Student* head = nullptr;
    int choice, id, pos;
    string name;

    while(true) {
        cout << "\n1. Insert Beginning";
        cout << "\n2. Insert End";
        cout << "\n3. Insert at Position";
        cout << "\n4. Search";
        cout << "\n5. Display Forward";
        cout << "\n6. Display Backward";
        cout << "\n7. Delete Beginning";
        cout << "\n8. Delete End";
        cout << "\n9. Delete at Position";
        cout << "\n0. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if(choice == 0) {
            break;
        }
        else if(choice == 1) {
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter ID: ";
            cin >> id;

            InsertBeg(head, name, id);
        }
        else if(choice == 2) {
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter ID: ";
            cin >> id;

            InsertEnd(head, name, id);
        }
        else if(choice == 3) {
            cout << "Enter name: ";
            cin >> name;
            cout << "Enter ID: ";
            cin >> id;
            cout << "Enter position: ";
            cin >> pos;

            if(!InsertAtPosition(head, name, id, pos)) {
                cout << "Invalid position\n";
            }
        }
        else if(choice == 4) {
            cout << "Enter ID: ";
            cin >> id;

            Student* result = Search(head, id);

            if(result != nullptr) {
                cout << result->name << " " << result->id << endl;
            }
            else {
                cout << "Student not found\n";
            }
        }
        else if(choice == 5) {
            displayForward(head);
        }
        else if(choice == 6) {
            displayBackWard(head);
        }
        else if(choice == 7) {
            DeleteBeg(head);
        }
        else if(choice == 8) {
            DeleteEnd(head);
        }
        else if(choice == 9) {
            cout << "Enter position: ";
            cin >> pos;

            DeleteAtPosition(head, pos);
        }
        else {
            cout << "Invalid choice\n";
        }
    }

    while(head != nullptr) {
        DeleteBeg(head);
    }

    return 0;
}
