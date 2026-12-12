//
// Created by zimmerh on 11/3/2026.
//

#ifndef CSC2210TERMPROJECT_BOOK_H
#define CSC2210TERMPROJECT_BOOK_H
#include "LibraryItem.h"


class Book : public LibraryItem {
    std::string author;
    int pages;
public:
    Book(int id, const std::string& title, int year, const std::string& author, int pages);

    Book();

    void displayInfo() override;
};


#endif //CSC2210TERMPROJECT_BOOK_H
