//Vivian Chang
//CIS 1202 Section 801
//07-30-24
#include "Book.h"
#include <iostream>
#include <iomanip>
using namespace std;


Book::Book() : BookID(0), Title(""), Author(""), Genre(""), PageCount(0), ReadingLevel(""), CoverMaterial(""), ShelfID(0) {}

Book::Book(int id, string title, string author, string genre, int pageCount, string readingLevel, string coverMaterial, int shelfID)
    : BookID(id), Title(title), Author(author), Genre(genre), PageCount(pageCount), ReadingLevel(readingLevel), CoverMaterial(coverMaterial), ShelfID(shelfID) {}

//get book info
int Book::getBookID() const { return BookID; }
string Book::getTitle() const { return Title; }
string Book::getAuthor() const { return Author; }

//formatting when displaying book info
void Book::display() const {
    cout << left << setw(10) << BookID
        << setw(40) << Title
        << setw(20) << Author
        << setw(25) << Genre
        << setw(10) << PageCount
        << setw(15) << ReadingLevel
        << setw(15) << CoverMaterial
        << setw(10) << ShelfID << endl;
}

//formatting when displaying RETURNED/UNRETURNED books' info
void Book::display(bool Returned) const
{
    cout << left << setw(40) << Title
        << setw(20) << Author
        << setw(25) << Genre
        << setw(10) << ShelfID;
}

//set book info
void Book::setBookID(int id) { BookID = id; }
void Book::setTitle(string title) { Title = title; }
void Book::setAuthor(string author) { Author = author; }
void Book::setGenre(string genre) { Genre = genre; }
void Book::setPageCount(int pageCount) { PageCount = pageCount; }
void Book::setReadingLevel(string readingLevel) { ReadingLevel = readingLevel; }
void Book::setCoverMaterial(string coverMaterial) { CoverMaterial = coverMaterial; }
void Book::setShelfID(int shelfID) { ShelfID = shelfID; }

bool Book::operator==(const Book& other) const {
    return Title == other.Title;
}
