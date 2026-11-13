//
// Created by zimmerh on 11/3/2026.
//

#ifndef CSC2210TERMPROJECT_LIBRARYITEM_H
#define CSC2210TERMPROJECT_LIBRARYITEM_H
#include <string>

using namespace std;

class LibraryItem {
    int id;
    string title;
    int year;
public:
    // Destructor and Constructor
    ~LibraryItem(); // DONE
    LibraryItem(int id, string& title, int year); // DONE

    // General Methods
    virtual void displayInfo();

    // Accessor methods
    int getId();
    string getTitle();
    int getYear();

    // No mutator methods for now
};


#endif //CSC2210TERMPROJECT_LIBRARYITEM_H

