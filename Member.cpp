//Vivian Chang
//CIS 1202 Section 801
//07-30-24
#include "Member.h"
#include <iostream>
#include <iomanip>
using namespace std;

Member::Member() : MemberID(0), LastName(""), FirstName(""), Email(""), Address(""), PhoneNum("") {}

Member::Member(int id, string lastName, string firstName, string email, string address, string phoneNum)
    : MemberID(id), LastName(lastName), FirstName(firstName), Email(email), Address(address), PhoneNum(phoneNum) {}

//get member info
int Member::getMemberID() const { return MemberID; }
string Member::getEmail() const { return Email; }
string Member::getLastName() const { return LastName; }
string Member::getFirstName() const { return FirstName; }

//formatting when member info is displayed
void Member::display() const {
    cout << left << setw(10) << MemberID
        << setw(20) << LastName
        << setw(20) << FirstName
        << setw(40) << Email
        << setw(30) << Address
        << setw(15) << PhoneNum << endl;
}

void Member::display(bool Returned) const
{
    cout << setw(40) << FirstName + " " + LastName;
}

//set member info
void Member::setMemberID(int id) { MemberID = id; }
void Member::setLastName(string lastName) { LastName = lastName; }
void Member::setFirstName(string firstName) { FirstName = firstName; }
void Member::setEmail(string email) { Email = email; }
void Member::setAddress(string address) { Address = address; }
void Member::setPhoneNum(string phoneNum) { PhoneNum = phoneNum; }

bool Member::operator==(const Member& other) const {
    return Email == other.Email;
}
