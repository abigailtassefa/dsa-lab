#include<iostream>
using namespace std;

struct customer{
    string name;
    int id;
    customer* next;

}; customer * head = NULL; 
 
void insert_at_the_beginning(customer *&head,string name, int id){
  
    customer* newNode = new customer;
    newNode->name = name;
    newNode->id = id;
    customer* curr= head;

    if (head==NULL){
        head = newNode;
        newNode->next=head;
        return;
    }
     while (curr->next!=head){
        curr=curr->next;
    }
    curr->next=newNode;
    newNode->next=head;
    head=newNode;
}

void insert_in_the_middle(customer *&head,string name, int id, int pos){
    customer* newNode = new customer;
    newNode->name = name;
    newNode->id = id;
    
    if (head==NULL){
        head = newNode;
        newNode->next=head;
        return;
    }
    if (pos <= 0) {
    cout << "Invalid position" << endl;
    return;
}

if (pos == 1) {
    insert_at_the_beginning(head, name, id);
    return;
}
    customer* curr= head;
    
    for (int i=1;i<pos-1;i++){
        if (curr->next == head) {
        break;
        }
        curr=curr->next;
    }
    newNode->next=curr->next;
    curr->next=newNode;

    

}

void delete_at_the_end(customer *&head)
{

if (head==NULL){
    cout<<"List is empty!";
    return;
}

//single node case 
if (head->next == head) {
    delete head;
    head = NULL;
    return;
}
    customer* curr= head;
while (curr->next->next!=head)
{
    curr=curr->next;
}
delete curr->next;
curr->next=head;
}




void search(customer *&head,int id){
    if(head == NULL){
        cout<<"List is empty";
        return;
    }
customer* curr=head;

do
{
      if (curr->id == id) {
        cout<<"The customer id is found at: "<<curr->name;
            return;
          }
     curr=curr->next;
} while(curr->next!=head);
cout<<"The customer id is not found";
}


void display_backward(customer *head){
    customer* curr=head;
    customer* prev;
    while( curr->next!=head){
        curr=curr->next;
    }
do {
    cout << curr->name << " " << curr->id << " -> ";

    prev = head;

    while (prev->next != curr) {
        prev = prev->next;
    }

    curr = prev;

} while (prev != head);


}


void display_forward(customer* head) {

    if (head == NULL) {
        cout << "List is empty";
        return;
    }

    customer* curr = head;

    do {
        cout << curr->name << " " << curr->id << " -> ";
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
        cout << "3. Delete from the end" << endl;
        cout << "4. Search customer" << endl;
        cout << "5. Display backward" << endl;
        cout << "6. Display forward" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "Enter name: ";
                getline(cin >> ws, name);

                cout << "Enter ID: ";
                cin >> id;

                insert_at_the_beginning(head, name, id);
                break;

            case 2:
                cout << "Enter name: ";
                getline(cin >> ws, name);

                cout << "Enter ID: ";
                cin >> id;

                cout << "Enter position: ";
                cin >> pos;

                insert_in_the_middle(head, name, id, pos);
                break;

            case 3:
                delete_at_the_end(head);
                break;

            case 4:
                cout << "Enter customer ID: ";
                cin >> id;

                search(head, id);
                break;

            case 5:
                display_backward(head);
                break;

            case 6:
                display_forward(head);
                break;

            case 0:
                cout << "Exiting..." << endl;
                break;

            default:
                cout << "Invalid choice" << endl;
        }

        // Automatically display after insertion,
        // deletion and searching
        if (choice >= 1 && choice <= 4) {
            cout << endl;
            display_forward(head);
        }

    } while (choice != 0);

    // Release allocated memory
    while (head != NULL) {
        delete_at_the_end(head);
    }

    return 0;

}