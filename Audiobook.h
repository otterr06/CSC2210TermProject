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
    /**
     * Constructs a new Audiobook object.
     * @param id id of the audiobook as a number
     * @param title title of the audiobook as a string
     * @param year year the audiobook was copyrighted
     * @param author author of the audiobook
     * @param pages pages of the book
     * @param duration duration of the audiobook, in minutes
     * @param narrator name of the narrator of the audiobook as a string
     * @throws invalid_argument if ID/year/pages/duration is not positive,
     *         or title/author/narrator is empty
     */
    Audiobook(int id, const std::string &title, int year, const std::string &author, int pages, int duration,
              const std::string &narrator);

    Audiobook();

    void displayInfo() override;
};


#endif //CSC2210TERMPROJECT_AUDIOBOOK_H
