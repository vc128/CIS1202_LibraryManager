//Vivian Chang
//CIS 1202 Section 801
//07-30-24
#ifndef LIBRARYMANAGEMENTSYSTEM_H
#define LIBRARYMANAGEMENTSYSTEM_H

#include "Book.h"
#include "Member.h"
#include "LoanHistory.h"
#include <vector>
#include <string>
using namespace std;

class LibraryManagementSystem {
private:
    vector<Book> books;
    vector<Member> members;
    vector<LoanHistory> loanHistories;
    int bookIDCounter;
    int memberIDCounter;
    int transactionIDCounter;
    void loadBooks();
    void saveBooks();
    void loadMembers();
    void saveMembers();
    void loadLoanHistories();
    void saveLoanHistories();

public:
    LibraryManagementSystem();
    void loadBooksFromCSV();
    void loadMembersFromCSV();
    void listBooks() const;
    void addBook();
    void deleteBook();
    Book* findBookByTitle(string Title);
    Member* findMemberByEmail(string Email);
    void listMembers() const;
    void addMember();
    void deleteMember();
    void listLoanHistory();
    void borrowBook();
    void returnBook();
};

#endif
