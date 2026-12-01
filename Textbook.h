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
    /**
     * Constructs a new textbook object.
     * @param id id of the textbook as a number
     * @param title title of the textbook as a string
     * @param year year the textbook was copyrighted
     * @param author author of the textbook
     * @param pages pages of the textbook
     * @param subject duration of the textbook, in minutes
     * @param edition name of the narrator of the textbook as a string
     * @throws invalid_argument if ID/year/pages/edition is not positive,
     *         or title/author/subject is empty
     */
    Textbook(int id, const std::string &title, int year, const std::string &author, int pages, const std::string &subject,
             int edition);

    Textbook();

    void displayInfo() override;
};


#endif //CSC2210TERMPROJECT_TEXTBOOK_H
