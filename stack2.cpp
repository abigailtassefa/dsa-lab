#include <iostream>
#include <string>
#include <cctype>
#include <cmath>
using namespace std;

struct Node{
    int data;
    Node* next;
}; 

void push(Node*& top, int value) { //similar to insert at the beginning of linked list
    Node* temp = new Node;
    temp->data = value;
    temp->next = top;
    top = temp;
}

int pop(Node*& top) { //similar to delete at the beginning of linked list
    Node* temp = top;
    int value = temp->data;

    top = top->next;
    delete temp;

    return value;
}

// 1. STRING REVERSING AND PALINDROME
void reverse_palindrome() {
    string str = "";
    string reversed = "";

    char st[100];
    int top = -1;
    cout << "Enter a string: ";
    cin >> str;

    for (int i = 0; i < str.length(); i++) {
      st[i] = str[i];
      top++;
}
while (top != -1) {
    reversed += st[top];
    top--;
}
 cout << "Reversed: " << reversed << endl;

    if (str == reversed)
        cout << "Palindrome\n";
    else
        cout << "Not palindrome\n";
}


// 2. DECIMAL TO BINARY
void decimal_to_binary(){
    Node* top = NULL;
    int n;
    int r;

    cout << "Enter decimal number: ";
    cin >> n;

      while (n != 0) {
        r = n % 2;
        push(top, r);
        n = n / 2;
    }
    cout << "Binary: ";
     while (top != NULL) {
        cout << pop(top);
    }
}

/* RULE: If you encounter an operand(A B...), push it.
If you encounter an operator(*+/..), pop two operands, calculate and push the result back.*/



//3.  POSTFIX EVALUATION
void evaluate_postfix() {
    int st[100];
    int top = -1;
    string exp;

    cout << "Enter postfix expression: ";
    cin>>exp;

    for (int i = 0; i < exp.length(); i++) {

        char ch = exp[i];
        if (isdigit(ch)) {
          top++;
           st[top] = ch - '0';
             }
    else if (ch == '~') { //for unary 
        int a = st[top];
         top--;

         int result = -a;

         top++;
         st[top] = result;
}
else {//for binary
    int b = st[top];
    top--;

    int a = st[top];
    top--;

    int result;


switch (ch) {
    case '+':
        result = a + b;
        break;

    case '-':
        result = a - b;
        break;

    case '*':
        result = a * b;
        break;

    case '/':
        result = a / b;
        break;  
}

//push back to stack 
top++;
st[top] = result;
}
    }

cout << "Result: " << st[top];

    
}


int main() {
    int choice;

    do {
        cout << "\n===== STACK APPLICATIONS =====\n";
        cout << "1. String reversing and palindrome\n";
        cout << "2. Decimal to binary conversion\n";
        cout << "3. Postfix evaluation\n";
    
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                reverse_palindrome();
                break;

            case 2:
                decimal_to_binary();
                break;

            case 3:
                evaluate_postfix();
                break;

            case 4:
                cout << "Not implemented yet\n";
                break;

            case 5:
                cout << "Exiting...";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while (choice != 5);

    return 0;
}

