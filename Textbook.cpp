//
// Created by zimmerh on 11/3/2026.
//

#include "Textbook.h"

#include <iostream>

#include "LibraryIO.h"

Textbook::Textbook(int id, const std::string &title, int year, const std::string &author, int pages,
                   const std::string &subject, int edition)
    : Book{id, title, year, author, pages}, subject{subject}, edition{edition} {
    if (subject.empty()) {
        throw std::invalid_argument("Subject cannot be empty.");
    }
    if (edition <= 0) {
        throw std::invalid_argument("Edition must be positive.");
    }
}

Textbook::Textbook()
    : Textbook(LibraryIO::request_id(),
    LibraryIO::request_line("Enter a title: "),
    LibraryIO::request_input<int>("Enter a year: "),
    LibraryIO::request_line("Enter author's name: "),
    LibraryIO::request_input<int>("Enter number of pages: "),
    LibraryIO::request_line("Enter subject: "),
    LibraryIO::request_input<int>("Enter edition: ")) {}

void Textbook::displayInfo() {
    std::cout << "TEXT";
    Book::displayInfo();
    std::cout << "Subject: " << subject << std::endl
              << "Edition: " << edition << std::endl;
}
