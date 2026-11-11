//
// Created by zimmerh on 11/11/2026.
//

#ifndef CSC2210TERMPROJECT_LIBRARYIO_H
#define CSC2210TERMPROJECT_LIBRARYIO_H

#include <functional>
#include <string>
#include <map>
#include <limits>

#include "Library.h"

using namespace std;

class LibraryIO {
public:
    explicit LibraryIO(Library *library);

    /**
     * Starts the io loop for this LibraryIO
     */
    void start();
private:
    // flag describes whether or not the input loop should continue
    bool should_exit {false};
    // contains a mapping of command-words to the command's behavior
    const map<string, function<void()>> commands_;

    /**
     * Uses std::cin to request input from user.
     *
     * @param prompt text to be displayed upon requesting input
     * @return user input
     */
    template<typename T>
    static T request_input(const string& prompt = "Enter a command: ");

    /**
     * generates a map of commands
     * @param library the library to be affected by the commands
     * @return the map of commands
     */
    map<string, function<void()>> generateCommands(Library *library);

    /**
     * Runs a command based on passed in input. The first word in input selects the command,
     * every part of user input after the command word is passed in as an argument to the command.
     *
     * @param input user input
     * @return true if a command is executed, false if otherwise
     */
    bool run_command(const string & input);
};

#endif //CSC2210TERMPROJECT_LIBRARYIO_H
