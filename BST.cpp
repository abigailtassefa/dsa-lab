#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *right= NULL;
    Node *left = NULL;
}; Node *rootptr = NULL;

void insert(Node*& rootptr, int value){
    
    Node* temp = new Node;
    temp->data = value;


    //case 1: the Tree is empty 
    if(rootptr==NULL){
        rootptr=temp;
        return;
    }

    //case 2: Tree is not empty 
     Node*curr= rootptr;
     bool executed =false;

    while(executed == false){
       

        if(temp->data < curr->data ){
            if (curr->left ==NULL)
            {
                curr->left=temp;
                executed=true;
            }
            else
                curr=curr->left;
        }
        
        else if(temp->data > curr->data ){
             if (curr->right ==NULL)
            {
                curr->right=temp;
                executed =true;
            }
            else
            curr=curr->right;
        }

        else {
            cout<<" Duplicate value. Rejected!";
            delete temp;
            executed = true;
        }
    }
}


void deleteCopyLeft(int value){

    Node* curr = rootptr;
    Node* parent = NULL;

    while(curr != NULL && curr->data != value){

        parent = curr;

        if(value < curr->data){
            curr = curr->left;
        }
        else{
            curr = curr->right;
        }
    }

    if(curr == NULL){
        cout << "Node not found";
        return;
    }

// Case 1: Node has no children

if(curr->left == NULL && curr->right == NULL){

    if(parent == NULL){
        rootptr = NULL;
    }
    else if(parent->left == curr){
        parent->left = NULL;
    }
    else{
        parent->right = NULL;
    }

    delete curr;
    return;
}
// Case 2: Node has one child

if(curr->left == NULL || curr->right == NULL){

    Node* child;

    if(curr->left != NULL){
        child = curr->left;
    }
    else{
        child = curr->right;
    }

    if(parent == NULL){
        rootptr = child;
    }
    else if(parent->left == curr){
        parent->left = child;
    }
    else{
        parent->right = child;
    }

    delete curr;
    return;
}

//2a. Deletion by Copying, Largest from Left.
// Case 3: Node has two children

Node* leftmax = curr->left;
Node* leftmaxParent = curr;

// Find largest from left
while(leftmax->right != NULL){
    leftmaxParent = leftmax;
    leftmax = leftmax->right;
}

// Copy data
curr->data = leftmax->data;

// Disconnect the original leftmax
if(leftmaxParent->left == leftmax){
    leftmaxParent->left = leftmax->left;
}
else{
    leftmaxParent->right = leftmax->left;
}

// Delete the original leftmax
delete leftmax;
}

void deleteCopyRight(int value){

    Node* curr = rootptr;
    Node* parent = NULL;

    while(curr != NULL && curr->data != value){

        parent = curr;

        if(value < curr->data){
            curr = curr->left;
        }
        else{
            curr = curr->right;
        }
    }

    if(curr == NULL){
        cout << "Node not found";
        return;
    }

// Case 1: Node has no children

if(curr->left == NULL && curr->right == NULL){

    if(parent == NULL){
        rootptr = NULL;
    }
    else if(parent->left == curr){
        parent->left = NULL;
    }
    else{
        parent->right = NULL;
    }

    delete curr;
    return;
}
// Case 2: Node has one child

if(curr->left == NULL || curr->right == NULL){

    Node* child;

    if(curr->left != NULL){
        child = curr->left;
    }
    else{
        child = curr->right;
    }

    if(parent == NULL){
        rootptr = child;
    }
    else if(parent->left == curr){
        parent->left = child;
    }
    else{
        parent->right = child;
    }

    delete curr;
    return;
}

//2b. Deletion by Copying, Smallest from Right.
// Case 3: Node has two children

Node* rightmin = curr->right;
Node* rightminParent = curr;

// Find smallest from right
while(rightmin->left != NULL){
    rightminParent = rightmin;
    rightmin = rightmin->left;
}

// Copy data
curr->data = rightmin->data;

// Reconnect the parent
if(rightminParent->left == rightmin){
    rightminParent->left = rightmin->right;
}
else{
    rightminParent->right = rightmin->right;
}

// Delete original rightmin
delete rightmin;
}

void deleteMergeLeft(int value){

    Node* curr = rootptr;
    Node* parent = NULL;

    while(curr != NULL && curr->data != value){

        parent = curr;

        if(value < curr->data){
            curr = curr->left;
        }
        else{
            curr = curr->right;
        }
    }

    if(curr == NULL){
        cout << "Node not found";
        return;
    }

// Case 1: Node has no children

if(curr->left == NULL && curr->right == NULL){

    if(parent == NULL){
        rootptr = NULL;
    }
    else if(parent->left == curr){
        parent->left = NULL;
    }
    else{
        parent->right = NULL;
    }

    delete curr;
    return;
}
// Case 2: Node has one child

if(curr->left == NULL || curr->right == NULL){

    Node* child;

    if(curr->left != NULL){
        child = curr->left;
    }
    else{
        child = curr->right;
    }

    if(parent == NULL){
        rootptr = child;
    }
    else if(parent->left == curr){
        parent->left = child;
    }
    else{
        parent->right = child;
    }

    delete curr;
    return;
}

//2c.void deleteMergeLeft
// Case 3: Node has two children

Node* leftmax = curr->left;

// Find largest from left
while(leftmax->right != NULL){
    leftmax = leftmax->right;
}

// Merge the two subtrees
leftmax->right = curr->right;

// Connect merged subtree to parent
if(parent == NULL){
    rootptr = curr->left;
}
else if(parent->left == curr){
    parent->left = curr->left;
}
else{
    parent->right = curr->left;
}

// Delete original node
delete curr;
}
void deleteMergeRight(int value){

    Node* curr = rootptr;
    Node* parent = NULL;

    while(curr != NULL && curr->data != value){

        parent = curr;

        if(value < curr->data){
            curr = curr->left;
        }
        else{
            curr = curr->right;
        }
    }

    if(curr == NULL){
        cout << "Node not found";
        return;
    }

// Case 1: Node has no children

if(curr->left == NULL && curr->right == NULL){

    if(parent == NULL){
        rootptr = NULL;
    }
    else if(parent->left == curr){
        parent->left = NULL;
    }
    else{
        parent->right = NULL;
    }

    delete curr;
    return;
}
// Case 2: Node has one child

if(curr->left == NULL || curr->right == NULL){

    Node* child;

    if(curr->left != NULL){
        child = curr->left;
    }
    else{
        child = curr->right;
    }

    if(parent == NULL){
        rootptr = child;
    }
    else if(parent->left == curr){
        parent->left = child;
    }
    else{
        parent->right = child;
    }

    delete curr;
    return;
}

//2d.
// Case 3: Node has two children

Node* rightmin = curr->right;

// Find smallest from right
while(rightmin->left != NULL){
    rightmin = rightmin->left;
}

// Merge the two subtrees
rightmin->left = curr->left;

// Connect merged subtree to parent
if(parent == NULL){
    rootptr = curr->right;
}
else if(parent->left == curr){
    parent->left = curr->right;
}
else{
    parent->right = curr->right;
}

// Delete original node
delete curr;
}

//3. Traversing the tree

void inorder(Node* curr){

    if(curr != NULL){

        inorder(curr->left);

        cout << curr->data << " ";

        inorder(curr->right);
    }
}

void preorder(Node* curr){

    if(curr != NULL){

        cout << curr->data << " ";

        preorder(curr->left);

        preorder(curr->right);
    }
}

void postorder(Node* curr){

    if(curr != NULL){

        postorder(curr->left);

        postorder(curr->right);

        cout << curr->data << " ";
    }
}

//4. Finding Maximum and Minimum Values
void findMin(){ 
    //leftmost node 

    Node* curr = rootptr;

    if(curr == NULL){
        cout << "Tree is empty";
        return;
    }

    while(curr->left != NULL){
        curr = curr->left;
    }

    cout << "Minimum value: " << curr->data;
}

void findMax(){
    //rightmost node

    Node* curr = rootptr;

    if(curr == NULL){
        cout << "Tree is empty";
        return;
    }

    while(curr->right != NULL){
        curr = curr->right;
    }

    cout << "Maximum value: " << curr->data;
}

//5. Searching for a value
void search(int value){

    Node* curr = rootptr;

    while(curr != NULL){

        if(curr->data == value){
            cout << "Node found!";
            return;
        }

        else if(value < curr->data){
            curr = curr->left;
        }

        else{
            curr = curr->right;
        }
    }

    cout << "Node not found!";
}

//6. Counting the number of nodes
int findSize(Node* curr){

    if(curr == NULL){
        return 0;
    }

    return 1 + countNodes(curr->left) + countNodes(curr->right);
}

int findHeight(Node* curr){

    if(curr == NULL){
        return -1;
    }

    return 1 + max(findHeight(curr->left), findHeight(curr->right));
}

void findLevel(int value){

    Node* curr = rootptr;
    int level = 1;

    while(curr != NULL){

        if(curr->data == value){
            cout << "Level: " << level;
            return;
        }

        else if(value < curr->data){
            curr = curr->left;
        }

        else{
            curr = curr->right;
        }

        level++;
    }

    cout << "Node not found";
}



int main(){

    int choice, value;
    char subchoice;

    do{
        cout << "\n========== BST MAIN MENU ==========\n";
        cout << "1. Insert a node\n";
        cout << "2. Delete a node\n";
        cout << "3. Traverse the tree\n";
        cout << "4. Find Maximum and Minimum\n";
        cout << "5. Search for a node\n";
        cout << "6. Find Size, Height and Level\n";
        cout << "7. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice){

            // 1. INSERTION
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;

                insert(rootptr, value);
                break;


            // 2. DELETION
            case 2:
                do{
                    cout << "\n===== DELETION MENU =====\n";
                    cout << "a. Copy - Largest from left\n";
                    cout << "b. Copy - Smallest from right\n";
                    cout << "c. Merge - Largest from left\n";
                    cout << "d. Merge - Smallest from right\n";
                    cout << "e. Return to Main Menu\n";

                    cout << "Enter your choice: ";
                    cin >> subchoice;

                    if(subchoice >= 'a' && subchoice <= 'd'){
                        cout << "Enter value to delete: ";
                        cin >> value;
                    }

                    switch(subchoice){

                        case 'a':
                            deleteCopyLeft(value);
                            break;

                        case 'b':
                            deleteCopyRight(value);
                            break;

                        case 'c':
                            deleteMergeLeft(value);
                            break;

                        case 'd':
                            deleteMergeRight(value);
                            break;

                        case 'e':
                            break;

                        default:
                            cout << "Invalid choice!";
                    }

                }while(subchoice != 'e');

                break;


            // 3. TRAVERSAL
            case 3:
                do{
                    cout << "\n===== TRAVERSAL MENU =====\n";
                    cout << "a. Inorder traversal\n";
                    cout << "b. Preorder traversal\n";
                    cout << "c. Postorder traversal\n";
                    cout << "d. Return to Main Menu\n";

                    cout << "Enter your choice: ";
                    cin >> subchoice;

                    switch(subchoice){

                        case 'a':
                            cout << "Inorder: ";
                            inorder(rootptr);
                            break;

                        case 'b':
                            cout << "Preorder: ";
                            preorder(rootptr);
                            break;

                        case 'c':
                            cout << "Postorder: ";
                            postorder(rootptr);
                            break;

                        case 'd':
                            break;

                        default:
                            cout << "Invalid choice!";
                    }

                    cout << endl;

                }while(subchoice != 'd');

                break;


            // 4. MAXIMUM AND MINIMUM
            case 4:
                findMax();
                cout << endl;

                findMin();
                cout << endl;
                break;


            // 5. SEARCHING
            case 5:
                cout << "Enter value to search: ";
                cin >> value;

                search(value);
                break;


            // 6. SIZE, HEIGHT AND LEVEL
            case 6:
                cout << "Size: " << findSize(rootptr) << endl;

                cout << "Height: " << findHeight(rootptr) << endl;

                cout << "Enter a node value to find its level: ";
                cin >> value;

                findLevel(value);
                break;


            // 7. EXIT
            case 7:
                cout << "Exiting program...";
                break;


            default:
                cout << "Invalid choice!";
        }

    }while(choice != 7);

    return 0;
}