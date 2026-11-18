#include<iostream>
#include<string>
#include<vector>
using namespace std;

struct  Student{
    string name;
    int ID;
    Student *next;
};  Student *head = nullptr;

void add_Student_to_end(string name, int ID, Student*& head){
     Student *temp=new  Student{name, ID,nullptr};

    if (head == nullptr) {
        head = temp;
    }
    else{
         Student *current = head;
        while (current->next != nullptr){
            current = current->next;
        }
        current->next = temp;
    }
}

void add_Student_to_beginning(string name, int ID, Student*& head) {
    Student *temp = new Student{name, ID, nullptr};
    temp ->next = head;
    head = temp;

}


bool add_Student_at_position(string name, int ID, Student*& head, int position){
    if (position == 0) {
        return false;
    }

    if(position == 1){
        add_Student_to_beginning(name, ID, head);
    }

    Student *current = head;
    for (int i = 0; i < position - 1 && current != nullptr; i++) {
        current = current->next;
    }

    if (current == nullptr) {
        return false;
    }
    Student *temp=new  Student();

    temp->next = current->next;
    current->next = temp;
}


void printList( Student* head) { //display forward
    
     Student* current = head;
    while (current != nullptr) {
        cout <<"Linked_List: " << current->name << " " << current->ID << " " << endl;
        current = current->next;
    }
}
// Reverse the links iteratively and return the new head.
Student* reverseList(Student* head) {
    Student* prev = nullptr;
    Student* current = head;

    while (current != nullptr) {
        Student* next = current->next; // Save the rest before changing the link.
        current->next = prev;
        prev = current;
        current = next;
    }

    return prev;
}


Student printListBackwards( Student* head){
      Student* nxt = NULL;
      Student *prev =NULL;
      Student* current = head;

      while(current !=NULL){
        nxt=current->next;
        current->next=prev;
        prev=current;
        current=nxt;
         return *prev;
      }
         
        }

Student* Search (Student* head,int ID){
    Student* temp= head;
    while (temp!= nullptr){
        if 
    }

}




     /* vector<int> arr;
      while (current != nullptr) {
        arr.push_back(current->ID);
        current = current->next;
      }
      cout << "Linked_List in reverse order: ";
      for (int i = static_cast<int>(arr.size()) - 1; i >= 0; i--) {
          cout << arr[i] << " ";
      }
      cout << endl;*/




int main(){

     cout<<"Enter name: ";
    cin>>temp-> name;
    cout<<"Enter ID: ";
    cin>>temp-> ID;


    add_Student_to_end();
    cout<<" Student added to end: ";
    printList(head);
    printListBackwards(head);

    add_Student_to_beginning();
    cout<<" Student added to the beginning";
    printList(head);


    int pos;
    cout<<"Enter a position: ";
    cin>>pos;
    add_Student_at_position(pos);
    cout<<"Student added at a position: ";
    printList(head);

    head = reverseList(head);
    cout << "Reversed linked list:" << endl;
    printList(head);
    

    return 0;

}
