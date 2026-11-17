//
// Created by zimmerh on 11/3/2026.
//

#include "Textbook.h"

#include <iostream>

Textbook::Textbook(int id, std::string &title, int year, std::string &author, int pages,
    const std::string &subject, int edition)
    : Book{id, title, year, author, pages}, subject{subject}, edition{edition} {
    if (subject.empty()) {
        throw std::invalid_argument("Subject cannot be empty.");
    }
    if (edition <= 0) {
        throw std::invalid_argument("Edition must be positive.");
    }
}

void Textbook::displayInfo() {
    std::cout << "TEXT";
    Book::displayInfo();
    std::cout << "Subject: " << subject << std::endl
              << "Edition: " << edition << std::endl;
}
