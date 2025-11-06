//Vivian Chang
//CIS 1202 Section 801
//07-30-24
#ifndef BOOK_H
#define BOOK_H

#include <string>
#include "Entity.h"
using namespace std;

class Book : public Entity {
private:
    int BookID;
    string Title;
    string Author;
    string Genre;
    int PageCount;
    string ReadingLevel;
    string CoverMaterial;
    int ShelfID;

public:
    Book();
    Book(int id, string title, string author, string genre, int pageCount, string readingLevel, string coverMaterial, int shelfID);
    int getBookID() const;
    string getTitle() const;
    string getAuthor() const;
    void display() const override;
    void display(bool Returned) const;
    void setBookID(int id);
    void setTitle(string title);
    void setAuthor(string author);
    void setGenre(string genre);
    void setPageCount(int pageCount);
    void setReadingLevel(string readingLevel);
    void setCoverMaterial(string coverMaterial);
    void setShelfID(int shelfID);
    bool operator==(const Book& other) const;
};

#endif

