//
// Created by zimmerh on 11/3/2026.
//

#ifndef CSC2210TERMPROJECT_TEXTBOOK_H
#define CSC2210TERMPROJECT_TEXTBOOK_H
#include "Book.h"


class Textbook : public Book {
    std::string subject;
    int edition;
public:
    void displayInfo() override;
};


#endif //CSC2210TERMPROJECT_TEXTBOOK_H
