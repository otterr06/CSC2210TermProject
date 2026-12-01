//
// Movie Header File
// Rylan Otter
//

#ifndef CSC2210TERMPROJECT_MOVIE_H
#define CSC2210TERMPROJECT_MOVIE_H
#include "LibraryItem.h"

using namespace std;

class Movie : public LibraryItem {
    string director;
    int duration; // in minutes (NOT SECONDS)
public:
    // Constructor and destructor
    Movie(int id, const string& title, int year, const string& director, int duration);

    Movie();

    ~Movie() override;

    // General methods
    void displayInfo() override;

    // Accessor methods
    string getDirector();
    int getDuration();
};


#endif //CSC2210TERMPROJECT_MOVIE_H