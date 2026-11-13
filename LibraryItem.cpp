//
// Created by zimmerh on 11/3/2026.
//

#include <iostream>
#include <ostream>

#include "LibraryItem.h"

using namespace std;

/**
 * Constructs a new generic library item object
 * @param id id of the library item as a number
 * @param title title of the library item as a string
 * @param year year the library item was copyrighted
 * TODO: Add validation to the fields, such as making it so IDs can't have leading zeros.
 */
LibraryItem::LibraryItem(int id, string& title, int year)
    : id(id), title(title), year(year) {
}

/**
 * Destroys a library item, deleting the attributes one-by-one.
 */
LibraryItem::~LibraryItem() {
    delete &year;
    delete &title;
    delete &id;
}

/**
 *
 * @return the ID of the library item as an integer
 */
int LibraryItem::getId() {
    return id;
}

/**
 *
 * @return the title of the library item as a string
 */
string LibraryItem::getTitle() {
    return title;
}

/**
 *
 * @return the year in which the library item was copyrighted
 */
int LibraryItem::getYear() {
    return year;
}

/**
 * Displays info about the library item in this format:<br><br>
 * LIBRARY ITEM<br>
 * ID: 1002<br>
 * Title: C++ Basics<br>
 * Year: 2022
 */
void LibraryItem::displayInfo() {
    cout << "LIBRARY ITEM" << endl; // LIBRARY ITEM
    cout << "ID: " << getId() << endl; // ID: 1002
    cout << "Title: " << getTitle() << endl; // Title: C++ Basics
    cout << "Year: " << getYear() << endl; // Year: 2022
}