//Vivian Chang
//CIS 1202 Section 801
//07-30-24
#ifndef LOANHISTORY_H
#define LOANHISTORY_H

#include <string>
#include "Book.h"
#include "Member.h"
using namespace std;

class LoanHistory {
private:
    int TransactionID;
    int MemberID;
    int BookID;
    struct tm LoanDate;
    struct tm DueDate;
    bool Returned;
    float fine = 0.0f;
    float dailyFine = 0.5;
    float maxFine = 100.0;

public:
    LoanHistory();
    LoanHistory(int transactionID, int memberID, int bookID, struct tm loanDate, struct tm dueDate, bool returned);
    int getTransactionID() const;
    int getBookID() const;
    int getMemberID() const;
    bool isReturned() const;
    void display() const;
    void display(Book LhBook, Member LhMember) const;
    void setTransactionID(int id);
    void setMemberID(int id);
    void setBookID(int id);
    void setLoanDate(string date);
    void setDueDate(string date);
    void setReturned(bool returned);
    float getFine() const;
    void calculateLateCharge();
};

#endif
