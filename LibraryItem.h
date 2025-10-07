#include <string>
#include <iostream>
#ifndef LIBRARYITEM_H
#define LIBRARYITEM_H

using namespace std;
class LibraryItem{
    protected:
        long itemId;
        string title;
        string author;
        bool available;

    public:
        LibraryItem(long id,const string& title, const string& author):
            itemId(id), author(author),title(title),available(true) {}

        virtual void displayItem() const = 0;
        virtual string getType() const = 0;
        virtual int getUnqiueId() const = 0;

        long getItemId(){
            return itemId;
        }

        string getTitle(){
            return title;
        }

        string getAuthor(){
            return author;
        }

        bool getStatus(){
            return available;
        }

        void setStatus(bool status){
            available = status;
        }

};

#endif