//
// Created by zimmerh on 11/3/2026.
//

#include "Audiobook.h"

#include <iostream>

Audiobook::Audiobook(int id, const std::string &title, int year, const std::string &author, int pages, int duration,
    const std::string &narrator)
    : Book{id, year, title, author, pages}, duration{duration}, narrator{narrator} {
    if (duration <= 0) {
        throw invalid_argument("Duration must be positive.");
    }
    if (narrator.empty()) {
        throw invalid_argument("Narrator cannot be empty.");
    }
}

void Audiobook::displayInfo() {
    std::cout << "AUDIO";
    Book::displayInfo();
    std::cout << "Duration: " << duration << std::endl
              << "Narrator: " << narrator << std::endl;
}
