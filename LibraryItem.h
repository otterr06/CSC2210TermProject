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
    virtual void displayInfo();
    int getId();
    std::string getTitle();
    ~LibraryItem();
};


#endif //CSC2210TERMPROJECT_LIBRARYITEM_H
