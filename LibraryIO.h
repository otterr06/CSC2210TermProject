//
// Created by zimmerh on 11/11/2026.
//

#ifndef CSC2210TERMPROJECT_LIBRARYIO_H
#define CSC2210TERMPROJECT_LIBRARYIO_H

#include <functional>
#include <string>
#include <sstream>
#include <map>
#include <iostream>
#include <limits>

#include "Library.h"

using namespace std;

class LibraryIO {
public:
    /**
     * Constructs a LibraryIO object to access an existing Library
     *
     * @param library The Library object to be accessed by this LibraryIO object
     */
    explicit LibraryIO(Library *library);

    /**
     * Starts the io loop for this LibraryIO
     */
    void start() const;

    /**
     * Uses std::cin to request input from user.
     *
     * @param prompt text to be displayed upon requesting input
     * @param fail_message text displayed when input fails
     * @return user input
     */
    template<typename T>
    static T request_input(const string& prompt, const string& fail_message = "Bad input, try again.");

    /**
     * Requests an input index corresponding to an array of options
     *
     * @param prompt text displayed to user before input
     * @param options a list of options to be displayed to the user
     * @param options_count number of possible inputs
     * @return the index entered by the user
     */
    static int request_input_from_options(const string& prompt, const string options[], int options_count);

    /**
     * Repeatedly requests an id from the user until a valid int is entered.
     * @return an id from user input
     */
    static int request_id();

    /**
     * Requests a string input from the user.
     *
     * @param prompt text displayed to user before input
     * @return user input or empty string if end of file reached
     */
    static string request_line(const string& prompt);

    /**
     * Checks if a user input is valid
     *
     * @param input user input to be checked
     * @param valid an array of valid inputs
     * @param n_valid the number of valid inputs
     * @return -1 if the input is invalid, else the index of input in valid
     */
    template<typename T>
    static int check_input(T input, const T valid[], int n_valid);

    /**
     * prints a message to the terminal describing the list of valid commands
     */
    static void help();
private:
    /** whether or not the input loop should continue*/
    bool should_exit {false};

    /** The library being accessed in the IO loop */
    Library *library_;

    /** contains a mapping of valid command-words to the command's behavior */
    const map<string, function<void()>> commands_;

    /**
     * generates a map of commands
     * @return the map of commands
     */
    map<string, function<void()>> generateCommands();

    /**
     * Runs a command based on passed in input. The first word in input selects the command,
     * every part of user input after the command word is passed in as an argument to the command.
     *
     * @param input user input
     * @return true if a command is executed, false if otherwise
     */
    bool run_command(const string & input) const;

    /**
     * Add an item to the library
     */
    void add() const;

    /**
     * Display all items in the library
     */
    void display() const;

    /**
     * Search for and display an item in the library
     */
    void search() const;

    /**
     * Remove an item from the library
     */
    void remove() const;

    /**
     * Exit the IO loop
     */
    void exit();
};

#endif //CSC2210TERMPROJECT_LIBRARYIO_H
