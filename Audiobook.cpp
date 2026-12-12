//
// Created by zimmerh on 11/3/2026.
//

#include "Audiobook.h"

#include <iostream>

#include "LibraryIO.h"

Audiobook::Audiobook(int id, const std::string &title, int year, const std::string &author, int pages, int duration,
                     const std::string &narrator)
    : Book{id, title, year, author, pages}, duration{duration}, narrator{narrator} {
    if (duration <= 0) {
        throw std::invalid_argument("Duration must be positive.");
    }
    if (narrator.empty()) {
        throw std::invalid_argument("Narrator cannot be empty.");
    }
}

Audiobook::Audiobook()
    : Audiobook(LibraryIO::request_id(),
    LibraryIO::request_line("Enter a title: "),
    LibraryIO::request_input<int>("Enter a year: "),
    LibraryIO::request_line("Enter author's name: "),
    LibraryIO::request_input<int>("Enter number of pages: "),
    LibraryIO::request_input<int>("Enter duration: "),
    LibraryIO::request_line("Enter narrator's name: ")) {}

void Audiobook::displayInfo() {
    std::cout << "AUDIO";
    Book::displayInfo();
    std::cout << "Duration: " << duration << std::endl
              << "Narrator: " << narrator << std::endl;
}
