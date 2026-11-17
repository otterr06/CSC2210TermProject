//
// Created by zimmerh on 11/3/2026.
//

#include "Book.h"
#include <iostream>

using namespace std;

Book::Book(int id,
           string& title,
           int year,
           string& author,
           int pages)
    : LibraryItem(id, title, year),
      author(author),
      pages(pages)
{
}

void Book::displayInfo() {
    cout << "Book ID: " << getId() << endl;
    cout << "Title: " << getTitle() << endl;
    cout << "Year: " << getYear() << endl;
    cout << "Author: " << author << endl;
    cout << "Pages: " << pages << endl;
}