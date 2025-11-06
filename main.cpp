//Vivian Chang
//CIS 1202 Section 801
//07-30-24
#include "LibraryManagementSystem.h"
#include <iostream>
using namespace std;

//all menus - main, books, members, borrowed books
void showMainMenu() {
    cout << "Main Menu: 1-Borrowed Books, 2-Books, 3-Members, 0-Exit" << endl;
}

void showBooksMenu() {
    cout << "Books Menu: 1-List Books, 2-Add Book, 3-Delete Book, 0-Back" << endl;
}

void showMembersMenu() {
    cout << "Members Menu: 1-List Members, 2-Add Member, 3-Delete Member, 0-Back" << endl;
}

void showBorrowedBooksMenu() {
    cout << "Borrowed Books Menu: 1-List Loan History, 2-Borrow Book, 3-Return Book, 0-Back" << endl;
}

int main() {
    LibraryManagementSystem lms;
    int mainChoice, subChoice;

    do {
        showMainMenu();
        cin >> mainChoice;

        switch (mainChoice) {
        case 1:
            do {
                //borrowed books menu
                showBorrowedBooksMenu();
                cin >> subChoice;
                switch (subChoice) {
                case 1:
                    lms.listLoanHistory();
                    break;
                case 2:
                    lms.borrowBook();
                    break;
                case 3:
                    lms.returnBook();
                    break;
                }
            } while (subChoice != 0);
            break;

        case 2:
            do {
                //show books menu
                showBooksMenu();
                cin >> subChoice;
                switch (subChoice) {
                case 1:
                    lms.listBooks();
                    break;
                case 2:
                    lms.addBook();
                    break;
                case 3:
                    lms.deleteBook();
                    break;
                }
            } while (subChoice != 0);
            break;

        case 3:
            do {
                //show members menu
                showMembersMenu();
                cin >> subChoice;
                switch (subChoice) {
                case 1:
                    lms.listMembers();
                    break;
                case 2:
                    lms.addMember();
                    break;
                case 3:
                    lms.deleteMember();
                    break;
                }
            } while (subChoice != 0);
            break;
        }
    } while (mainChoice != 0);

    return 0;
}
