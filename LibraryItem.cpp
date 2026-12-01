
//
// Generic Library Item Class
// Rylan Otter
//

#include <iostream>
#include <stdexcept>

#include "LibraryItem.h"

#include "LibraryIO.h"

using namespace std;

/**
 * Constructs a new generic library item object.
 * @param id id of the library item as a number
 * @param title title of the library item as a string
 * @param year year the library item was copyrighted
 * @throws invalid_argument if ID and/or year are not positive,
 *         or title is empty
 */
LibraryItem::LibraryItem(int id, const string& title, int year)
    : id(id), title(title), year(year) {
    if (id <= 0) {
        throw invalid_argument("ID must be positive.");
    }
    if (title.empty()) {
        throw invalid_argument("Title cannot be empty.");
    }
    if (year <= 0) {
        throw invalid_argument("Year must be positive.");
    }
}

/**
 * Uses LibraryIO to create a LibraryItem
 */
LibraryItem::LibraryItem()
    : LibraryItem(LibraryIO::request_id(),
        LibraryIO::request_line("Enter a title: "),
        LibraryIO::request_input<int>("Enter a year: ")) {}

/**
 * Destroys a LibraryItem object.
 */
LibraryItem::~LibraryItem() = default;

/**
 * Returns the ID of the library item.
 * @return the ID of the library item as an integer
 */
int LibraryItem::getId() {
    return id;
}

/**
 * Returns the title of the library item.
 * @return the title of the library item as a string
 */
string LibraryItem::getTitle() {
    return title;
}

/**
 * Returns the year of the library item.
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
