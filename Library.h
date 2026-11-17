//
// Created by zimmerh on 11/3/2026.
//

#ifndef CSC2210TERMPROJECT_LIBRARY_H
#define CSC2210TERMPROJECT_LIBRARY_H
#include "LibraryItem.h"


class Library {
    int count;
    int capacity;
    LibraryItem** items;

public:
    Library();
    void addItem();
    void displayAll();
    void searchById(int id);
    void searchByTitle(std::string title);
    void deleteItem(int id);
    bool idExists(int id);
    ~Library();
};


#endif //CSC2210TERM