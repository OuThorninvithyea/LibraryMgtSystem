#include <string>
#include <iostream>
#include <iomanip>
#include "LibraryItem.h"
#include "Member.h"

using namespace std;

class Borrow{
    private:
        int loanId;
        LibraryItem* item;
        Member* member;
        string dueDate;
    
    public:
        Borrow(int id,LibraryItem* item,Member* member,const string& dueDate)
            :loanId(id),item(item),member(member),dueDate(dueDate){}

        void displayLoan(){
            cout << left
             << setw(8) << loanId << " | "
             << setw(20) << (dueDate.length() > 24 ? dueDate.substr(0, 24) + "." : dueDate) << " | "
             << setw(20) << (member->getName().length() > 19 ? member->getName().substr(0, 19) + "." : member->getName()) << " | "
             << setw(10) << member->getMemberId() << " | "
             << setw(20) << (item->getTitle().length() > 19 ? item->getTitle().substr(0, 19) + "." : item->getTitle())  << " | "
             << setw(10) << item->getItemId()
             << endl;
        }

        int getLoanId(){
            return loanId;
        }

        string getDueDate(){
            return dueDate;
        }

        LibraryItem* getLibraryItem(){
            return item;
        }

        Member* getMember(){
            return member;
        }
        
};