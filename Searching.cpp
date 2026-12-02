#include<iostream>
#include <array>
#include <vector>
using namespace std;


int linear_search(int target, vector<int>list,int n){
    int index=-1;
    for(int i=0; i<n; i++){
        if(list[i]==target){
            index=i;
            break;
        }
        return index;   
    }
}

int binary_search(int target, int list[],int n){
    int index;
    int start; 
    int end;
    int middle=(start+end)/2;

    if(target==middle){
        index=middle;
        return index;
    }
    else{

    //if target is greater than middle search right means make the left side start 
     if (target>middle){
        start=middle+1;
    }
    //if target is less than middle search left means make the right side end 
    else if (target<middle){
        end=middle-1;
    }

    while(start<end){
       if( list[middle]==target){
        index=middle;
        return index;
       }
       else 
       return -1;

    }


}


}



int main(){
      int choice;
     vector<int> list;
     int target;




    cout<<"------WELCOME TO SEARCHING ALGO------";
  
    cout<<"enter the array you want to search from: ";
    for(int i; i< list.size();i++){
        cin>>list[i];
    }
    int n= list.size();
    cout<<"Enter the target you are searching";
    cin>>target;

  

    cout<<"Choose the type of seaching you want to use: \n"
    <<"Enter 1 for Linear search \n" 
   <<" Enter 2 for Binary search  \n";
   cin>>choice;
   if(choice==1){
    cout<<"Result: "<<linear_search(target,list[],n);
    
}
else if(choice==2){
     cout<<"Result: "<<binary_search(target,list[],n);
}
else cout<<"Invalid choice input";
  
return 0;
    
}