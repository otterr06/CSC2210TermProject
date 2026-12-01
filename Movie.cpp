
//
// Movie Class
// Rylan Otter
//

#include <iostream>
#include <stdexcept>
#include "Movie.h"

#include "LibraryIO.h"
using namespace std;

/**
 * Constructs a new movie object.
 * @param id id of the movie as a number
 * @param title title of the movie as a string
 * @param year year the movie was released
 * @param director director of the movie as a string
 * @param duration duration of the movie (in minutes) as an integer
 * @throws invalid_argument if the ID or year is not positive,
 *         the title or director is empty, or duration is not positive
 */
Movie::Movie(int id, const string& title, int year, const string& director, int duration)
    : LibraryItem(id, title, year),
      director(director),
      duration(duration) {
    if (director.empty()) {
        throw invalid_argument("Empty director");
    }
    if (duration <= 0) {
        throw invalid_argument("Duration must be positive");
    }
}

Movie::Movie()
    : Movie(LibraryIO::request_id(),
    LibraryIO::request_line("Enter a title: "),
    LibraryIO::request_input<int>("Enter a year: "),
    LibraryIO::request_line("Enter director's name: "),
    LibraryIO::request_input<int>("Enter duration: ")) {}

/**
 * Destroys the movie object.
 */
Movie::~Movie() {}

/**
 * Displays the movie's information to the console.
 * Includes the movie's ID, title, release year,
 * director, and duration in minutes.
 */
void Movie::displayInfo() {
    cout << "MOVIE" << endl; // MOVIE
    cout << "ID: " << getId() << endl; // ID: 1001
    cout << "Title: " << getTitle() << endl; // Title: Toy Story
    cout << "Year: " << getYear() << endl; // Year: 1995
    cout << "Director: " << getDirector() << endl; // Director: John Lasseter
    cout << "Duration: " << getDuration() << " minutes" << endl; // Duration: 81 minutes
}

// ACCESSOR METHODS

/**
 * Returns the director of the movie.
 * @return the director's name as a string
 */
string Movie::getDirector() {
    return director;
}

/**
 * Returns the duration of the movie.
 * @return the movie's duration (in minutes)
 */
int Movie::getDuration() {
    return duration;
}
