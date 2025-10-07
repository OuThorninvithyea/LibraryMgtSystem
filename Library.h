#include <iostream>
#include <cstring>
#include <cstdlib>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>

#include "LibraryItem.h"
#include "Book.h"
#include "Magazine.h"
#include "DVD.h"
#include "Member.h"
#include "LibraryItem.h"
#include "Borrow.h"

using namespace std;

//It takes the "YYYY-MM-DD" string and converts the year, month, and day
//It checks if the current time (now) is numerically greater
//than the due time. If it is, the due date has passed, and the item is considered late (true).
bool isDueDatePassed(const std::string& dueDateStr) {
    std::tm due_tm = {};
    due_tm.tm_year = std::stoi(dueDateStr.substr(0, 4)) - 1900;
    due_tm.tm_mon = std::stoi(dueDateStr.substr(5, 2)) - 1;
    due_tm.tm_mday = std::stoi(dueDateStr.substr(8, 2));
    due_tm.tm_hour = 23;
    due_tm.tm_min = 59;
    due_tm.tm_sec = 59;
    
    std::time_t now = std::time(nullptr);
    std::tm* now_tm = std::localtime(&now);

    std::time_t due_time = std::mktime(&due_tm);
    
    return now > due_time;
}

class Library{
    vector<LibraryItem*> items;
    vector<Member*> members;
    vector<Borrow*> borrows;

    //Generate random id with rand() function for item, member, and borrow
    long itemIdGenerator(){
        long long itemId;
        srand(time(0));
        itemId = rand();
        return itemId;
    }

    long memberIdGenerator(){
        long long itemId;
        srand(time(0) + 1);
        itemId = rand();
        return itemId;
    }

    long loanIdGenerator(){
        long long itemId;
        srand(time(0) + 2);
        itemId = rand();
        return itemId;
    }

    public:
        Library(){
            loadItemFromFile();
            loadMemberFromFile();
            loadLoanFromFile();
        }

        void addNewItem(){
            string title,author;
            int uniqueItemId,typeChoice;
            LibraryItem* newItem = nullptr;

            cout<<"---> Add new Item <---"<<endl;
            cin.ignore();
            cout<<"Enter title: ";
            getline(cin,title);
            cout<<"Enter author: ";
            getline(cin,author);
            cout<<"Select item type: \n1. Book \n2. Magazine \n3. DVD \nChoice: ";
            cin>>typeChoice;

            switch (typeChoice)
            {
                case 1:
                    cout<<"Enter Book ISBN: ";
                    cin>>uniqueItemId;
                    newItem = new Book(itemIdGenerator(),title,author,uniqueItemId);
                    break;
                
                case 2:
                    cout<<"Enter Magazine Issue Number: ";
                    cin>>uniqueItemId;
                    newItem = new Magazine(itemIdGenerator(),title,author,uniqueItemId);
                    break;

                case 3:
                    cout<<"Enter DVD Code: ";
                    cin>>uniqueItemId;
                    newItem = new DVD(itemIdGenerator(),title,author,uniqueItemId);
                    break;
                
                default:
                    cout<<"Pick number between 1-3. Try again!"<<endl;
                    break;
            }

            if(newItem){
                items.push_back(newItem);

            }
        }

        void displayAllItems(){
            cout<<"---> Display all library items <---"<<endl<<endl;
            cout << left
              << setw(8) << "ID" << " | "
              << setw(20) << "Title" << " | "
              << setw(20) << "Author" << " | "
              << setw(15) << "ISBN" << " | "
              << setw(12) << "Status" << " | "
              << setw(10) << "Type"
              << endl;
            cout << string(105, '-') << endl;
            for(LibraryItem* item : items){
                item->displayItem();
            }
            cout<<endl;
        }

        void deleteItem(){
            int deleteId;
            LibraryItem* storeDeleteItem = nullptr;
            cout<<"---> Delete Library Item <---"<<endl;

            cout<<"Enter Item ID to delete: ";
            cin>>deleteId;
            for(LibraryItem* item : items){
                if(deleteId == item->getItemId()){
                    storeDeleteItem = item;
                    break;
                }
            }

            if(!storeDeleteItem){
                cout<<"Library Item Id not found. Try again!"<<endl<<endl;
                return;
            }

            auto delItem = find(items.begin(),items.end(),storeDeleteItem);
            int indexItem = distance(items.begin(),delItem);
            cout<<"Delete Item Index: "<<indexItem<<endl;
            items.erase(items.begin() + indexItem);
        }

        void updateItem(){
            cout<<"---> Update Library Item <---"<<endl;
            int updateId;
            LibraryItem* storeUpdateItem = nullptr;
            string title,author;
            int uniqueItemId,typeChoice;

            cout<<"Enter Item ID to Update: ";
            cin>>updateId;
            for(LibraryItem* item : items){
                if(updateId == item->getItemId()){
                    storeUpdateItem = item;
                    break;
                }
            }

            if(!storeUpdateItem){
                cout<<"Library Item Id not found. Try again!"<<endl<<endl;
                return;
            }

            if(!storeUpdateItem->getStatus()){
                cout<<"-> Item status: borrowed,Cannot update! <-"<<endl<<endl;
                return;
            }

            auto updateItem = find(items.begin(),items.end(),storeUpdateItem);
            int indexItem = distance(items.begin(),updateItem);

            cin.ignore();
            cout<<"Enter title: ";
            getline(cin,title);
            cout<<"Enter author: ";
            getline(cin,author);
            cout<<"Select item type: \n1. Book \n2. Magazine \n3. DVD \nChoice: ";
            cin>>typeChoice;

            switch (typeChoice)
            {
                case 1:
                    cout<<"Enter Book ISBN: ";
                    cin>>uniqueItemId;
                    items[indexItem] = new Book(storeUpdateItem->getItemId(),title,author,uniqueItemId);
                    break;
                
                case 2:
                    cout<<"Enter Magazine Issue Number: ";
                    cin>>uniqueItemId;
                    items[indexItem] = new Magazine(storeUpdateItem->getItemId(),title,author,uniqueItemId);
                    break;

                case 3:
                    cout<<"Enter DVD Code: ";
                    cin>>uniqueItemId;
                    items[indexItem] = new DVD(storeUpdateItem->getItemId(),title,author,uniqueItemId);
                    break;
                
                default:
                    cout<<"Pick number between 1-3. Try again!"<<endl;
                    break;
            }

            cout<<"Update Item Success!"<<endl;

        }

        void addNewMember(){
            cout<<"---> Add New Member <---"<<endl;
            string name,email;
            Member* addMember;

            cin.ignore();
            cout<<"Enter member name: ";
            getline(cin,name);
            cout<<"Enter member email: ";
            getline(cin,email);
            addMember = new Member(memberIdGenerator(),name,email);
            members.push_back(addMember);
            cout<<endl;
        }

        void displayMember(){
            cout<<"---> Display all Members <---"<<endl<<endl;
            cout << left
              << setw(8) << "ID" << " | "
              << setw(25) << "Name" << " | "
              << setw(20) << "Email"
              << endl;
            cout << string(65, '-') << endl;
            for(Member* member : members){
                member->displayMember();
            }
            cout<<endl;
        }

        void addNewLoan(){
            cout<<"---> Add New Loan <---"<<endl;
            auto now = chrono::system_clock::now();
            Member* loanMember = nullptr;
            LibraryItem* loanItem = nullptr;
            Borrow* loan;
            int memberId,itemId;
            string dueDate;
            int days;

            cout<<"Enter member Id to loan: ";
            cin>>memberId;
            for(Member* member: members){
                if(memberId == member->getMemberId()){
                    loanMember = member;
                }
            }

            if(!loanMember){
                cout<<"---> Member Id not found! <---"<<endl<<endl;
                return;
            }

            cout<<"Enter item Id to loan item: ";
            cin>>itemId;

            for(LibraryItem* item : items){
                if(itemId == item->getItemId()){
                    loanItem = item;
                    break;
                }
            }

            if(!loanItem){
                cout<<"---> Library Item Id not found! <---"<<endl<<endl;
                return;
            }

            if(!loanItem->getStatus()){
                cout<<"---> Library Item cannot rent. Status: Borrowed <---"<<endl<<endl;
                return;
            }

            auto updateItem = find(items.begin(),items.end(),loanItem);
            int indexItem = distance(items.begin(),updateItem);
            loanItem->setStatus(false);
            items[indexItem] = loanItem;

            cout<<"Enter number of days for renting item (due date): ";
            cin>>days;

            auto future = now + chrono::hours(24 * days);
            time_t rentingDate = chrono::system_clock::to_time_t(future);
            tm* time_info = localtime(&rentingDate);


            stringstream ss;
            ss << put_time(time_info, "%Y-%m-%d");
            string time_str = ss.str();
            dueDate = time_str;

            loan = new Borrow(loanIdGenerator(),loanItem,loanMember,dueDate);
            borrows.push_back(loan);
            cout<<"Renting Item to Member success!"<<endl<<endl;
        }

        void displayAllloan(){
            cout<<"---> Display All Renting Items <---"<<endl<<endl;
            cout << left
              << setw(8) << "ID" << " | "
              << setw(20) << "Due Date" << " | "
              << setw(20) << "Member Name" << " | "
              << setw(10) << "Member Id" << " | "
              << setw(20) << "Item Name" << " | "
              << setw(10) << "Item Id"
              << endl;
            cout << string(105, '-') << endl;
            for(Borrow* loan: borrows){
                loan->displayLoan();
            }
            cout<<endl;
        }

        //Return Item from member including calculating the fine if it overdue
        void returnLoanItem(){
            int loanId;
            Borrow* returnLoan = nullptr;
            LibraryItem* loanItem;
            string dueDate;

            cout<<"---> Return Renting Item <---"<<endl;
            cout<<"Enter loan Id to return item: ";
            cin>>loanId;
            for(Borrow* loan : borrows){
                if(loanId == loan->getLoanId()){
                    returnLoan = loan;
                }
            }

            if(!returnLoan){
                cout<<"---> Loan Id not found! <---"<<endl<<endl;
                return;
            }

            auto delLoan = find(borrows.begin(),borrows.end(),returnLoan);
            dueDate = returnLoan->getDueDate();
            int indexItem = distance(borrows.begin(),delLoan);
            cout<<"Delete Loan Index: "<<indexItem<<endl;
            borrows.erase(borrows.begin() + indexItem);

            for(LibraryItem* item : items){
                if(returnLoan->getLibraryItem()->getItemId() == item->getItemId()){
                    loanItem = item;
                    break;
                }
            }

            if(!loanItem){
                cout<<"---> Returned item no longer exists in library items! <---"<<endl<<endl;
                return;
            }

            auto updateItem = find(items.begin(),items.end(),loanItem);
            int indexItem2 = distance(items.begin(),updateItem);
            loanItem->setStatus(true);
            items[indexItem2] = loanItem;

            if(isDueDatePassed(dueDate)){
                cout<<">> Items returned passed due date. Fine: 3$! <<"<<endl;
            }else{
                cout<<">> Items returned before due date. No Fine! <<"<<endl;
            }
            cout<<"---> Return Item success <---"<<endl<<endl;
        }

        //Get each data from the file load it into vector
        void loadLoanFromFile(){
            ifstream file_loan("Borrow.txt", ios::in);
            if (!file_loan.is_open()) {
                cerr << "Failed to open Borrow.txt" << endl;
                return;
            }

            string line;
            while (getline(file_loan,line))
            {
                if (line.empty()) continue;
                
                istringstream iss(line);
                string type, itemId, title, author, uniqueId,status;
                bool getStatus;
                string memberId,name,email;
                string loanId,dueDate;

                getline(iss,loanId,',');
                getline(iss,dueDate,',');
                getline(iss, type, ',');
                getline(iss, itemId, ',');
                getline(iss, title, ',');
                getline(iss, author, ',');
                getline(iss, uniqueId, ',');
                getline(iss, status,',');
                getline(iss, memberId,',');
                getline(iss,name,',');
                getline(iss,email);
                
                LibraryItem* itemSet = nullptr;
                if (type == "book") {
                    itemSet = new Book(stoi(itemId), title, author, stoi(uniqueId));
                } else if (type == "magazine") {
                    itemSet = new Magazine(stoi(itemId), title, author, stoi(uniqueId));
                } else if (type == "dvd") {
                    itemSet = new DVD(stoi(itemId), title, author, stoi(uniqueId));
                }

                istringstream(status) >> getStatus;
                itemSet->setStatus(getStatus);
                
                Member* member = nullptr;
                member = new Member(stoi(memberId),name,email);

                Borrow* loan = nullptr;
                loan = new Borrow(stoi(loanId),itemSet,member,dueDate);

                if(loan){
                    borrows.push_back(loan);
                }
            }
            
        }

        void loadItemFromFile() {
            ifstream file_item("Items.txt", ios::in);
            if (!file_item.is_open()) {
                cerr << "Failed to open Items.txt" << endl;
                return;
            }

            string line;
            while (getline(file_item, line)) {
                if (line.empty()) continue;
                
                istringstream iss(line);
                string type, itemId, title, author, uniqueId,status;
                bool getStatus;
                
                getline(iss, type, ',');
                getline(iss, itemId, ',');
                getline(iss, title, ',');
                getline(iss, author, ',');
                getline(iss, uniqueId, ',');
                getline(iss, status);
                
                LibraryItem* itemSet = nullptr;
                if (type == "book") {
                    itemSet = new Book(stoi(itemId), title, author, stoi(uniqueId));
                } else if (type == "magazine") {
                    itemSet = new Magazine(stoi(itemId), title, author, stoi(uniqueId));
                } else if (type == "dvd") {
                    itemSet = new DVD(stoi(itemId), title, author, stoi(uniqueId));
                }
                
                if (itemSet) {
                    istringstream(status) >> getStatus;
                    itemSet->setStatus(getStatus);
                    items.push_back(itemSet);
                }
            }
            file_item.close();
        }

        void loadMemberFromFile(){
            ifstream file_member("Member.txt",ios::in);
            if(!file_member.is_open()){
                cerr << "Failed to open Member.txt for reading" <<endl;
                return;
            }

            string line;
            while (getline(file_member,line))
            {
               if(line.empty()) continue;

               istringstream iss(line);
               string memberId,name,email;


               getline(iss, memberId,',');
               getline(iss,name,',');
               getline(iss,email);

               Member* member = nullptr;
               member = new Member(stoi(memberId),name,email);
               if(member){
                members.push_back(member);
               }
            }
            file_member.close();
        }

        //Save each data in object as string in the file
        void saveLoanToFile(){
            ofstream file_loan("Borrow.txt", ios::out);

            if(!file_loan.is_open()){
                cerr << "Failed to open Borrow.txt for writing" << endl;
                return;
            }

            for(auto loan: borrows){
                file_loan << loan->getLoanId() << ","
                        <<loan->getDueDate()<<","
                        <<loan->getLibraryItem()->getType()<<","
                        <<loan->getLibraryItem()->getItemId()<<","
                        <<loan->getLibraryItem()->getTitle()<<","
                        <<loan->getLibraryItem()->getAuthor()<<","
                        <<loan->getLibraryItem()->getUnqiueId()<<","
                        <<loan->getLibraryItem()->getStatus()<<","
                        <<loan->getMember()->getMemberId()<<","
                        <<loan->getMember()->getName()<<","
                        <<loan->getMember()->getEmail()<<"\n";
            }
            file_loan.close();
        }

        void saveItemsToFile() {
            ofstream file_item("Items.txt", ios::out);
            if (!file_item.is_open()) {
                cerr << "Failed to open Items.txt for writing" << endl;
                return;
            }
            
            for (auto item : items) {
                // Save as CSV or another parseable format
                file_item << item->getType() << ","
                        << item->getItemId() << ","
                        << item->getTitle() << ","
                        << item->getAuthor() << ","
                        << item->getUnqiueId() << ","
                        << item->getStatus() << "\n";
            }
            file_item.close();
        }

        void saveMemberToFile(){
            ofstream file_member("Member.txt", ios::out);
            if(!file_member.is_open()){
                cerr << "Failed to open Member.txt for writing" <<endl;
                return;
            }

            for(auto member: members){
                file_member << member->getMemberId()<<","
                            << member->getName()<<","
                            << member->getEmail()<<"\n";
            }

            file_member.close();
        }
};