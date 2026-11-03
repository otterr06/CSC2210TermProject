//
// Created by zimmerh on 11/3/2026.
//

#ifndef CSC2210TERMPROJECT_MOVIE_H
#define CSC2210TERMPROJECT_MOVIE_H
#include "LibraryItem.h"


class Movie : LibraryItem {
    std::string director;
    int duration;
public:
    void displayInfo() override;
};


#endif //CSC2210TERMPROJECT_MOVIE_H
