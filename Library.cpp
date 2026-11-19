//
// Created by zimmerh on 11/3/2026.
//
#include <iostream>
#include <string>
#include "Library.h"
#include "LibraryItem.h"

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

    int id;
    int year;
    string title;

    while (true) {
        cout << "Enter Item ID: ";

        if (!(cin >> id)) {
            cout << "Error: ID must be a number." << endl;

            cin.clear();
            cin.ignore(1000, '\n');
        }
        else if (id <= 0) {
            cout << "Error: ID must be positive." << endl;
        }
        else if (idExists(id)) {
            cout << "Error: ID already exists." << endl;
        }
        else {
            cin.ignore(1000, '\n');
            break;
        }
    }

    // cin.ignore();

    while (true) {
        cout << "Enter Item Title: ";

        getline(cin, title);

        if (title.empty()) {
            cout << "Error: Title cannot be empty." << endl;
        }
        else {
            break;
        }
    }

    while (true) {
        cout << "Enter Item Year: ";

        if (!(cin >> year)) {
            cout << "Error: Year must be a number." << endl;

            cin.clear();
            cin.ignore(1000, '\n');
        }
        else if (year < 1000 || year > 2100) {
            cout << "Error: Enter a valid year." << endl;
        }
        else {
            break;
        }
    }

    items[count] = new LibraryItem(id, title, year);
    count++;

    cout << "Item added successfully!" << endl;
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