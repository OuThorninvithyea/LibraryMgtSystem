#include <string>
#include <iostream>
#ifndef MEMBER_H
#define MEMBER_H

using namespace std;
class Member{
    private:
        int memberId;
        string name;
        string email;
    
    public:
        Member(int id,const string& name, const string& email)
            :memberId(id), name(name), email(email) {}
        
        void displayMember(){
            cout << left
             << setw(8) << memberId << " | "
             << setw(25) << (name.length() > 24 ? name.substr(0, 24) + "." : name) << " | "
             << setw(20) << (email.length() > 19 ? email.substr(0, 19) + "." : email)
             << endl;
        }

        int getMemberId(){
            return memberId;
        }

        string getName(){
            return name;
        }

        string getEmail(){
            return email;
        }
};

#endif