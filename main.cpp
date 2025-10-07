//Group member: Khun Vathanak, Eng Lychheak, Ou Thorninvithyea
#include <iostream>
#include "Library.h"

using namespace std;


int main(){
    Library library;
    int op;

    while (true)
    {
        cout<<"[1]. Add Items"<<endl;
        cout<<"[2]. Display All Items"<<endl;
        cout<<"[3]. Delete Library Item"<<endl;
        cout<<"[4]. Update Library Item"<<endl;
        cout<<"[5]. Add New Member"<<endl;
        cout<<"[6]. Display All Member"<<endl;
        cout<<"[7]. Add New Borrow Item"<<endl;
        cout<<"[8]. Display All Borrowed Items"<<endl;
        cout<<"[9]. Return borrwoed Item"<<endl;
        cout<<"[0]. Exit & Save"<<endl;
        cout<<"Enter the option number: ";cin>>op;
        cout<<endl;
        switch (op)
        {
        case 1:
            library.addNewItem();
            break;

        case 2:
            library.displayAllItems();
            break;
        
        case 3: 
            library.deleteItem();
            break;
        
        case 4:
            library.updateItem();
            break;
        
        case 5:
            library.addNewMember();
            break;
        
        case 6:
            library.displayMember();
            break;

        case 7:
            library.addNewLoan();
            break;

        case 8:
            library.displayAllloan();
            break;
        
        case 9:
            library.returnLoanItem();
            break;

        case 0:
            library.saveItemsToFile();
            library.saveMemberToFile();
            library.saveLoanToFile();
            cout<<"Exiting program..."<<endl;
            exit(0);
            break;
        
        default:
            cout<<"Try again!"<<endl<<endl;
            break;
        }
    }
    
}