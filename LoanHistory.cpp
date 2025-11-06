//Vivian Chang
//CIS 1202 Section 801
//07-30-24
#include "LoanHistory.h"
#include <iostream>
#include <iomanip>
#include <time.h>
#include <sstream>
#include <ctime>
using namespace std;

extern "C" char* strptime(const char* s,
    const char* f,
    struct tm* tm) {

    istringstream input(s);
    input.imbue(locale(setlocale(LC_ALL, nullptr)));
    input >> get_time(tm, f);
    if (input.fail()) {
        return nullptr;
    }
    return (char*)(s + input.tellg());
}

LoanHistory::LoanHistory() : TransactionID(0), MemberID(0), BookID(0), Returned(false) {}

LoanHistory::LoanHistory(int transactionID, int memberID, int bookID, struct tm loanDate, struct tm dueDate, bool returned)
    : TransactionID(transactionID), MemberID(memberID), BookID(bookID), LoanDate(loanDate), DueDate(dueDate), Returned(returned) {}

//get loan history info
int LoanHistory::getTransactionID() const { return TransactionID; }
int LoanHistory::getBookID() const { return BookID; }
int LoanHistory::getMemberID() const { return MemberID; }
bool LoanHistory::isReturned() const { return Returned; }

//formatting when loan history info is displayed
void LoanHistory::display() const
{
    char strLoanDate[20], strDueDate[20];
    strftime(strLoanDate, 20, "%m/%d/%Y", &LoanDate);
    strftime(strDueDate, 20, "%%m/%d/%Y", &DueDate);
    cout << setw(10) << BookID
        << setw(10) << MemberID
        << setw(12) << strLoanDate
        << setw(12) << strDueDate
        << setw(10) << (Returned ? "Yes" : "No")
        << endl;
}

//overload function to display more details for Book and Member
void LoanHistory::display(Book LhBook, Member LhMember) const {
    char strLoanDate[20], strDueDate[20];
    strftime(strLoanDate, 20, "%m/%d/%Y", &LoanDate);
    strftime(strDueDate, 20, "%m/%d/%Y", &DueDate);
    LhBook.display(Returned);
    LhMember.display(Returned);
    cout << setw(12) << strLoanDate
        << setw(12) << strDueDate
        << setw(10) << (Returned ? "Yes" : "No");
    cout.imbue(locale("en_US.UTF-8"));
    cout << showbase << put_money(fine*100) << endl;
}

//set values for loan history: transactionID, memberID, bookID, loanDate, dueDate
void LoanHistory::setTransactionID(int id) { TransactionID = id; }
void LoanHistory::setMemberID(int id) { MemberID = id; }
void LoanHistory::setBookID(int id) { BookID = id; }
void LoanHistory::setLoanDate(string date) { 
    struct tm tm = { 0 };
    if (strptime(date.c_str(), "%m/%d/%Y", &tm))
        LoanDate = tm;
    else
        throw invalid_argument("date is invalid");
}
void LoanHistory::setDueDate(string date) { 
    struct tm tm = {0};
    if (strptime(date.c_str(), "%m/%d/%Y", &tm))
    {
        DueDate = tm;
        calculateLateCharge();
    }
    else
        throw invalid_argument("date is invalid");

}
void LoanHistory::setReturned(bool returned) { Returned = returned; }

float LoanHistory::getFine()  const { return fine; }

//in case of late returns, calculate fines
void LoanHistory::calculateLateCharge()
{
    if (Returned)
    {
        fine = 0.0f;
    }
    time_t tmDue = mktime(&DueDate);
    time_t now =time(0);

    // Calculate difference in seconds
    double seconds = difftime(now, tmDue);

    if (seconds <= 0)
    {
        fine = 0.0f;
    }
    else
    {
        // Convert seconds to days
        int days = static_cast<int>(seconds / 86400);
        float charge = days * dailyFine;
        if (charge > maxFine)
            fine = maxFine;
        else
            fine = charge;
    }

}
