//
// Created by zimmerh on 11/3/2026.
//

#ifndef CSC2210TERMPROJECT_AUDIOBOOK_H
#define CSC2210TERMPROJECT_AUDIOBOOK_H

#include "Book.h"


class Audiobook : public Book {
    std::string narrator;
    int duration;
public:
    void displayInfo() override;
};


#endif //CSC2210TERMPROJECT_AUDIOBOOK_H
