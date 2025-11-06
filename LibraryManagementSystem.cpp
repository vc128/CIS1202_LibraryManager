//Vivian Chang
//CIS 1202 Section 801
//07-30-24
#include "LibraryManagementSystem.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

LibraryManagementSystem::LibraryManagementSystem() : bookIDCounter(1), memberIDCounter(1), transactionIDCounter(1) {
    loadBooksFromCSV();
    loadMembersFromCSV();
    loadLoanHistories();
}

//read books.csv file to get book info
void LibraryManagementSystem::loadBooksFromCSV() {
    ifstream inFile("books.csv");
    if (!inFile) {
        cerr << "Error opening file books.csv." << endl;
        return;
    }    
    string line;
    getline(inFile, line);
    while (getline(inFile, line)) {
        istringstream ss(line);
        string token;
        Book book;
        int id, pageCount, shelfID;
        string title, author, genre, readingLevel, coverMaterial;

        getline(ss, title, ',');
        book.setTitle(title);

        getline(ss, author, ',');
        book.setAuthor(author);

        getline(ss, genre, ',');
        book.setGenre(genre);

        getline(ss, token, ',');
        pageCount = stoi(token);
        book.setPageCount(pageCount);

        getline(ss, readingLevel, ',');
        book.setReadingLevel(readingLevel);

        getline(ss, coverMaterial, ',');
        book.setCoverMaterial(coverMaterial);

        getline(ss, token, ',');
        shelfID = stoi(token);
        book.setShelfID(shelfID);

        getline(ss, token, ',');
        id = stoi(token);
        book.setBookID(id);

        books.push_back(book);
    }
    inFile.close();
}

//read members.csv file to get member info
void LibraryManagementSystem::loadMembersFromCSV() {
    ifstream inFile("members.csv");
    if (!inFile) {
        cerr << "Error opening file members.csv." << endl;
        return;
    }
    string line;
    getline(inFile, line);
    while (getline(inFile, line)) {
        istringstream ss(line);
        string token;
        Member member;
        int id;
        string lastName, firstName, email, address, phoneNum;

        getline(ss, lastName, ',');
        member.setLastName(lastName);

        getline(ss, firstName, ',');
        member.setFirstName(firstName);

        getline(ss, email, ',');
        member.setEmail(email);

        getline(ss, address, ',');
        member.setAddress(address);

        getline(ss, phoneNum, ',');
        member.setPhoneNum(phoneNum);

        getline(ss, token, ',');
        id = stoi(token);
        member.setMemberID(id);

        members.push_back(member);
    }
    inFile.close();
}

//load user inputted book info into books.dat
void LibraryManagementSystem::loadBooks() {
    ifstream inFile("Books.dat", ios::binary);
    if (inFile.is_open()) {
        Book book;
        while (inFile.read(reinterpret_cast<char*>(&book), sizeof(Book))) {
            books.push_back(book);
        }
        inFile.close();
    }
}

//save user inputted book info into books.dat
void LibraryManagementSystem::saveBooks() {
    ofstream outFile("Books.dat", ios::binary);
    if (outFile.is_open()) {
        for (const auto& book : books) {
            outFile.write(reinterpret_cast<const char*>(&book), sizeof(Book));
        }
        outFile.close();
    }
}

//load user inputted member info into members.dat
void LibraryManagementSystem::loadMembers() {
    ifstream inFile("Members.dat", ios::binary);
    if (inFile.is_open()) {
        Member member;
        while (inFile.read(reinterpret_cast<char*>(&member), sizeof(Member))) {
            members.push_back(member);
        }
        inFile.close();
    }
}

//save user inputted member info into members.dat
void LibraryManagementSystem::saveMembers() {
    ofstream outFile("Members.dat", ios::binary);
    if (outFile.is_open()) {
        for (const auto& member : members) {
            outFile.write(reinterpret_cast<const char*>(&member), sizeof(Member));
        }
        outFile.close();
    }
}

//load user inputted loan history info into members.dat
void LibraryManagementSystem::loadLoanHistories() {
    ifstream inFile("LoanHistory.dat", ios::binary);
    if (inFile.is_open()) {
        LoanHistory loan;
        while (inFile.read(reinterpret_cast<char*>(&loan), sizeof(LoanHistory))) {
            loanHistories.push_back(loan);
        }
        inFile.close();
    }
}

//save user inputted loan history info into members.dat
void LibraryManagementSystem::saveLoanHistories() {
    ofstream outFile("LoanHistory.dat", ios::binary);
    if (outFile.is_open()) {
        for (const auto& loan : loanHistories) {
            outFile.write(reinterpret_cast<const char*>(&loan), sizeof(LoanHistory));
        }
        outFile.close();
    }
}

//display book info headers + books
void LibraryManagementSystem::listBooks() const {
    cout << left << setw(10) << "BookID" << setw(40) << "Title" << setw(20) << "Author" << setw(25) << "Genre" << setw(10) << "Pages" << setw(15) << "ReadingLevel" << setw(15) << "CoverMaterial" << setw(10) << "ShelfID" << endl;
    cout << string(135, '-') << endl;
    for (const auto& book : books) {
        book.display();
    }
}

//prompt user for necessary book info to add a new book
void LibraryManagementSystem::addBook() {
    Book newBook;
    newBook.setBookID(bookIDCounter++);
    string title, author, genre, readingLevel, coverMaterial;
    int pageCount, shelfID;

    cout << "Enter Title: ";
    cin.ignore();
    std::getline(cin, title);
    newBook.setTitle(title);

    cout << "Enter Author: ";
    std::getline(cin, author);
    newBook.setAuthor(author);

    cout << "Enter Genre: ";
    std::getline(cin, genre);
    newBook.setGenre(genre);

    cout << "Enter PageCount: ";
    cin >> pageCount;
    newBook.setPageCount(pageCount);

    cout << "Enter ReadingLevel: ";
    cin.ignore();
    std::getline(cin, readingLevel);
    newBook.setReadingLevel(readingLevel);

    cout << "Enter CoverMaterial: ";
    std::getline(cin, coverMaterial);
    newBook.setCoverMaterial(coverMaterial);

    cout << "Enter ShelfID: ";
    cin >> shelfID;
    newBook.setShelfID(shelfID);

    auto it = find(books.begin(), books.end(), newBook);
    if (it != books.end()) {
        cout << "Error: Book already exists." << endl;
    }
    else {
        books.push_back(newBook);
        saveBooks();
        cout << "Book added successfully." << endl;
    }
}

//delete book info from file
void LibraryManagementSystem::deleteBook() {
    string title;
    cout << "Enter Title of the book to delete: ";
    cin.ignore();
    std::getline(cin, title);

    //validation 1 - can find the book
    auto it = find_if(books.begin(), books.end(), [title](Book b){ return b.getTitle() == title; });
    if (it == books.end()) {
        cout << "Error: Book not found." << endl;
        return;
    }
    //validation 2 - book should not be borrowed
    int bookID = it->getBookID();
    auto loanIt = find_if(loanHistories.begin(), loanHistories.end(), [bookID](LoanHistory lh) { return lh.getBookID() == bookID; });
    if (loanIt != loanHistories.end())
    {
        cout << "Error: Book is borrowed." << endl;
        return;
    }
    books.erase(it);
    saveBooks();
    cout << "Book deleted successfully." << endl;
}

//search for book title
Book* LibraryManagementSystem::findBookByTitle(string Title)
{
    auto it = find_if(books.begin(), books.end(), [Title](Book b) { return b.getTitle() == Title; });
    if (it == books.end()) {
        return nullptr;
    }
    else {
        return it._Ptr;
    }
}

//search for member email
Member* LibraryManagementSystem::findMemberByEmail(string Email)
{
    auto it = find_if(members.begin(), members.end(), [Email](Member m) { return m.getEmail() == Email; });
    if (it == members.end()) {
        return nullptr;
    }
    else {
        return it._Ptr;
    }
}

//display member info headers + members
void LibraryManagementSystem::listMembers() const {
    cout << left << setw(10) << "MemberID" << setw(20) << "LastName" << setw(20) << "FirstName" << setw(40) << "Email" << setw(30) << "Address" << setw(15) << "PhoneNum" << endl;
    cout << string(135, '-') << endl;
    for (const auto& member : members) {
        member.display();
    }
}

//prompt user for necessary info to add a new member
void LibraryManagementSystem::addMember() {
    Member newMember;
    newMember.setMemberID(memberIDCounter++);
    string lastName, firstName, email, address, phoneNum;

    cout << "Enter LastName: ";
    cin.ignore();
    std::getline(cin, lastName);
    newMember.setLastName(lastName);

    cout << "Enter FirstName: ";
    std::getline(cin, firstName);
    newMember.setFirstName(firstName);

    cout << "Enter Email: ";
    std::getline(cin, email);
    newMember.setEmail(email);

    cout << "Enter Address: ";
    std::getline(cin, address);
    newMember.setAddress(address);

    cout << "Enter PhoneNum: ";
    std::getline(cin, phoneNum);
    newMember.setPhoneNum(phoneNum);

    auto it = find(members.begin(), members.end(), newMember);
    if (it != members.end()) {
        cout << "Error: Member already exists." << endl;
    }
    else {
        members.push_back(newMember);
        saveMembers();
        cout << "Member added successfully." << endl;
    }
}

//delete member using email
void LibraryManagementSystem::deleteMember() {
    string email;
    cout << "Enter Email of the member to delete: ";
    cin.ignore();
    std::getline(cin, email);

    //validation 1 - can find member
    auto it = find_if(members.begin(), members.end(), [email](Member m) { return m.getEmail() == email; });
    if (it == members.end()) {
        cout << "Error: Member not found." << endl;
        return;
    }
    //validation 2 - member cannot borrow book
    int memberID = it->getMemberID();
    auto loanIt = find_if(loanHistories.begin(), loanHistories.end(), [memberID](LoanHistory lh) { return lh.getMemberID() == memberID; });
    if (loanIt != loanHistories.end())
    {
        cout << "Error: Member has borrowed book." << endl;
        return;
    }

    members.erase(it);
    saveMembers();
    cout << "Member deleted successfully." << endl;
}

void LibraryManagementSystem::listLoanHistory() {
    cout << left << setw(40) << "Title" << setw(20) << "Author" << setw(25) << "Genre" << setw(10) << "ShelfID" << setw(40) << "Member Name" << setw(12) << "LoanDate" << setw(12) << "DueDate" << setw(10) << "Returned" << setw(10) << "Fine" << endl;
    cout << string(180, '-') << endl;
    for (const auto& loan : loanHistories) {
        int bookID = loan.getBookID();
        auto bookIt = find_if(books.begin(), books.end(), [bookID](Book b) { return b.getBookID() == bookID; });
        int memberID = loan.getMemberID();
        auto memberIt = find_if(members.begin(), members.end(), [memberID](Member m) { return m.getMemberID() == memberID; });
        loan.display(*bookIt, *memberIt);
    }
}

//prompt user to enter info to borrow book (member email, book title)
void LibraryManagementSystem::borrowBook() {
    LoanHistory newLoan;
    newLoan.setTransactionID(transactionIDCounter++);
    //int memberID, bookID;
    string loanDate, dueDate, title, email;

    cout << "Enter Member Email to borrow book: ";
    cin.ignore();
    std::getline(cin, email);

    Member* memberIt = findMemberByEmail(email);
    if (!memberIt) {
        cout << "Error: Member not found." << endl;
        return;
    }
    else {
        newLoan.setMemberID(memberIt->getMemberID());
    }

    cout << "Enter Title of the book to borrow: ";
    //cin.ignore();
    std::getline(cin, title);

    Book* bookIt = findBookByTitle(title);
    if (!bookIt) {
        cout << "Error: Book not found." << endl;
        return;
    }
    else {
        newLoan.setBookID(bookIt->getBookID());
    }

    cout << "Enter LoanDate: ";
    //cin.ignore();
    std::getline(cin, loanDate);
    newLoan.setLoanDate(loanDate);

    cout << "Enter DueDate: ";
    std::getline(cin, dueDate);
    newLoan.setDueDate(dueDate);

    newLoan.setReturned(false);

    loanHistories.push_back(newLoan);
    saveLoanHistories();
    cout << "Book borrowed successfully." << endl;
}

//return book
void LibraryManagementSystem::returnBook() {
    string title;
    cout << "Enter Title of the book to return: ";
    cin.ignore();
    std::getline(cin, title);

    //auto bookIt = find_if(books.begin(), books.end(), [title](Book b){ return b.getTitle() == title; });
    Book* bookIt = findBookByTitle(title);
    if (!bookIt) {
        cout << "Error: Book not found." << endl;
    }
    else {
        int bookID = bookIt->getBookID();
        auto it = find_if(loanHistories.begin(), loanHistories.end(), [bookID](LoanHistory lh) { return lh.getBookID() == bookID; });
        if (it == loanHistories.end()) {
            cout << "Error: Book not found or already returned." << endl;
        }
        else {
            it->setReturned(true);
            saveLoanHistories();
            cout << "Book returned successfully." << endl;
        }
    }
}
