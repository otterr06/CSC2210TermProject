//
// Generic Library Item Header File
// Rylan Otter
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
    virtual ~LibraryItem(); // DONE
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

