//
// Created by zimmerh on 11/3/2026.
//

#include "Book.h"
#include <iostream>

#include "LibraryIO.h"

using namespace std;

Book::Book(int id,
           const string& title,
           int year,
           const string& author,
           int pages)
    : LibraryItem(id, title, year),
      author(author),
      pages(pages)
{
    if (author.empty()) {
        throw invalid_argument("Author cannot be empty.");
    }

    if (pages <= 0) {
        throw invalid_argument("Pages must be positive.");
    }
}

Book::Book()
    : Book(LibraryIO::request_id(),
    LibraryIO::request_line("Enter a title: "),
    LibraryIO::request_input<int>("Enter a year: "),
    LibraryIO::request_line("Enter author's name: "),
    LibraryIO::request_input<int>("Enter number of pages: ")) {
}

void Book::displayInfo() {
    cout << "Book ID: " << getId() << endl;
    cout << "Title: " << getTitle() << endl;
    cout << "Year: " << getYear() << endl;
    cout << "Author: " << author << endl;
    cout << "Pages: " << pages << endl;
}
