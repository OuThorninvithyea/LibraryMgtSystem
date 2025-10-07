#include <string>
#include <iostream>
#include "LibraryItem.h"
#ifndef DVD_H
#define DVD_H

class DVD: public LibraryItem{
    private:
        int dvd_code;
    public:
        DVD(long id,const string& title, const string& author, int code)
            : LibraryItem(id,title,author),dvd_code(code){}

        void displayItem() const override{
            cout << left
             << setw(8) << itemId << " | "
             << setw(20) << (title.length() > 24 ? title.substr(0, 24) + "." : title) << " | "
             << setw(20) << (author.length() > 19 ? author.substr(0, 19) + "." : author) << " | "
             << setw(15) << dvd_code << " | "
             << setw(12) << (available ? "Available" : "Borrowed") << " | "
             << setw(10) << getType()
             << endl;
        }

        string getType() const override{
            return "dvd";
        }

        int getUnqiueId() const override{
            return dvd_code;
        }
};

#endif