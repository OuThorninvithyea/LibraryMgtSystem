#include <string>
#include <iostream>
#include "LibraryItem.h"
#ifndef MAGAZINE_H
#define MAGAZINE_H

class Magazine: public LibraryItem{
    private:
        int issue_number;
    public: 
        Magazine(long id,const string& title, const string& author, int issue)
            : LibraryItem(id,title,author),issue_number(issue){}

        void displayItem() const override{
            cout << left
             << setw(8) << itemId << " | "
             << setw(20) << (title.length() > 24 ? title.substr(0, 24) + "." : title) << " | "
             << setw(20) << (author.length() > 19 ? author.substr(0, 19) + "." : author) << " | "
             << setw(15) << issue_number << " | "
             << setw(12) << (available ? "Available" : "Borrowed") << " | "
             << setw(10) << getType()
             << endl;
        }

        string getType() const override{
            return "magazine";
        }

        int getUnqiueId() const override{
            return issue_number;
        }
};

#endif