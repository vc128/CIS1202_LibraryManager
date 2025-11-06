//Vivian Chang
//CIS 1202 Section 801
//07-30-24
#ifndef MEMBER_H
#define MEMBER_H

#include <string>
#include "Entity.h"
using namespace std;

class Member : public Entity {
private:
    int MemberID;
    string LastName;
    string FirstName;
    string Email;
    string Address;
    string PhoneNum;

public:
    Member();
    Member(int id, string lastName, string firstName, string email, string address, string phoneNum);
    int getMemberID() const;
    string getEmail() const;
    string getLastName() const;
    string getFirstName() const;
    void display() const override;
    void display(bool Returned) const;
    void setMemberID(int id);
    void setLastName(string lastName);
    void setFirstName(string firstName);
    void setEmail(string email);
    void setAddress(string address);
    void setPhoneNum(string phoneNum);
    bool operator==(const Member& other) const;
};

#endif
