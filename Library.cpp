//
// Created by zimmerh on 11/3/2026.
//
#include <iostream>
#include <string>
#include "Library.h"

#include "Audiobook.h"
#include "Book.h"
#include "LibraryIO.h"
#include "LibraryItem.h"
#include "Movie.h"
#include "Textbook.h"

using namespace std;

// Constructor
Library::Library() {
    count = 0;
    capacity = 10;
    items = new LibraryItem*[capacity];
}

// Add a new item
void Library::addItem() {
    if (count >= capacity) {
        cout << "Library is full!" << endl;
        return;
    }

    try {
        int num_types = 5;
        const string types[] {"LIBRARY_ITEM", "BOOK", "MOVIE", "TEXTBOOK", "AUDIOBOOK"};

        bool done = false;
        LibraryItem* item = nullptr;

        while (!done) {
            done = true;
            switch (LibraryIO::request_input_from_options(
                "What kind of library item will be added?", types, num_types)
                    ) {
                case 0: {
                    item = new LibraryItem();
                    break;
                } case 1: {
                    item = new Book();
                    break;
                } case 2: {
                    item = new Movie();
                    break;
                } case 3: {
                    item = new Textbook();
                    break;
                } case 4: {
                    item = new Audiobook();
                    break;
                } default:
                    done = false;
                    cout << "Type \"LIBRARY_ITEM\", \"BOOK\", \"MOVIE\", \"TEXTBOOK\", or \"AUDIOBOOK\"" << endl;
                    }
        }

        if (idExists(item->getId())) {
            delete item;
            throw invalid_argument("Duplicate ID is not allowed.");
        }

        items[count] = item;
        count++;

        cout << "Item added successfully!" << endl;
    }  catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// Display all items
void Library::displayAll() {
    if (count == 0) {
        cout << "Library is empty." << endl;
        return;
    }

    for (int i = 0; i < count; i++) {
        items[i]->displayInfo();
    }
}

// Search item by ID
void Library::searchById(int id) {
    for (int i = 0; i < count; i++) {
        if (items[i]->getId() == id) {
            cout << "Item found:" << endl;
            items[i]->displayInfo();
            return;
        }
    }

    cout << "Item not found!" << endl;
}

// Search item by title
void Library::searchByTitle(string title) {
    for (int i = 0; i < count; i++) {
        if (items[i]->getTitle() == title) {
            cout << "Item found:" << endl;
            items[i]->displayInfo();
            return;
        }
    }

    cout << "Item not found!" << endl;
}

// Delete item by ID
void Library::deleteItem(int id) {
    for (int i = 0; i < count; i++) {
        if (items[i]->getId() == id) {
            delete items[i];

            for (int j = i; j < count - 1; j++) {
                items[j] = items[j + 1];
            }

            count--;

            cout << "Item deleted successfully!" << endl;
            return;
        }
    }

    cout << "Item not found!" << endl;
}


// Helper function to check if id exists
bool Library::idExists(int id) {
    for (int i = 0; i < count; i++) {
        if (items[i]->getId() == id) {
            return true;
        }
    }

    return false;
}

// Destructor
Library::~Library() {
    for (int i = 0; i < count; i++) {
        delete items[i];
    }

    delete[] items;
}