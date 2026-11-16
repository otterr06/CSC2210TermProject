//
// Created by zimmerh on 11/3/2026.
//

#include "Textbook.h"

#include <iostream>

Textbook::Textbook(int id, const std::string &title, int year, const std::string &author, int pages,
    const std::string &subject, int edition)
    : Book{id, year, title, author, pages}, subject{subject}, edition{edition} {
    if (subject.empty()) {
        throw invalid_argument("Subject cannot be empty.");
    }
    if (edition <= 0) {
        throw invalid_argument("Edition must be positive.");
    }
}

void Textbook::displayInfo() {
    std::cout << "TEXT";
    Book::displayInfo();
    std::cout << "Subject: " << subject << std::endl
              << "Edition: " << edition << std::endl;
}
