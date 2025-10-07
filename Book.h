#include <string>
#include <iostream>
#include "LibraryItem.h"
#ifndef BOOK_H
#define BOOK_H

using namespace std;
class Book: public LibraryItem{
    private:
        int ISBN;

    public: 
        Book(long id,const string& title, const string& author, int isbn)
            : LibraryItem(id,title,author),ISBN(isbn){}

        void displayItem() const override{

            cout << left
             << setw(8) << itemId << " | "
             << setw(20) << (title.length() > 24 ? title.substr(0, 24) + "." : title) << " | "
             << setw(20) << (author.length() > 19 ? author.substr(0, 19) + "." : author) << " | "
             << setw(15) << ISBN << " | "
             << setw(12) << (available ? "Available" : "Borrowed") << " | "
             << setw(10) << getType()
             << endl;
        }

        string getType() const override{
            return "book";
        }

        int getUnqiueId() const override{
            return ISBN;
        }
};

#endif
