//
// Created by zimmerh on 11/3/2026.
//

#ifndef CSC2210TERMPROJECT_LIBRARYITEM_H
#define CSC2210TERMPROJECT_LIBRARYITEM_H
#include <string>


class LibraryItem {
    int id;
    std::string title;
    int year;
public:
    LibraryItem(int id, const std::string& title, int year);

    LibraryItem();

    virtual void displayInfo();
    int getId();
    std::string getTitle();
    virtual ~LibraryItem();
    int getYear();
};


#endif //CSC2210TERMPROJECT_LIBRARYITEM_H
