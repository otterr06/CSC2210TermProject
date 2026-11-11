//
// Created by zimmerh on 11/6/2026.
//

#include <functional>
#include <iostream>
#include <limits>
#include <string>
#include <map>

#include "Library.h"

using namespace std;

static const auto LIBRARY = new Library();
static bool should_exit = false;

/**
 * Uses std::cin to request input from user.
 *
 * @param prompt text to be displayed upon requesting input
 * @return user input
 */
template<typename T>
static T request_input(const string& prompt = "Enter a command: ") {
    T input;
    cout << prompt;
    cin >> input;
    cout << endl;
    return input;
}

/**
 * Runs a command based on passed in input. The first word in input selects the command,
 * every part of user input after the command word is passed in as an argument to the command.
 *
 * @param input user input
 * @param commands
 * @return true if a command is executed, false if otherwise
 */
static bool run_command(const string & input, map<string, function<void()>> commands) {
    const int space_idx = input.find(' ');

    const string key = input.substr(0, space_idx);
    const string args = space_idx < input.length() ? input.substr(space_idx + 1) : "";

    const auto cmd = commands.find(key);
    const bool success = cmd != commands.end();

    if (success) {
        cmd->second();
    }

    return success;
}

/**
 * Maps command words to their associated functions
 */
static const map<string, function<void()>> COMMANDS {
    {"ADD", [] { // TODO
        cout << "adding..." << endl;
        cout << "Item added to library" << endl;
    }},

    {"DISPLAY", [] {
        cout << "displaying..." << endl;
        LIBRARY->displayAll();
        cout << "All LibraryItems displayed" << endl;
    }},

    {"SEARCH", [] { // TODO: display the found LibraryItem
        const int id = request_input<int>("Enter an id or title: ");
        string input;
        cout << "searching..." << endl;
        if (cin.good()) {
            LIBRARY->searchById(id);
            input = to_string(id);
        } else {
            cin.clear();
            cin >> input;
            LIBRARY->searchByTitle(input);
        }
        cout << "Library item " << input << " displayed" << endl;
    }},

    {"REMOVE", [] {
        int id{};
        id = request_input<int>("Enter an id: ");
        while (cin.fail()) {
            cout << "invalid id" << endl;
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            id = request_input<int>("Enter an id: ");
        }

        cout << "removing..." << endl;
        LIBRARY->deleteItem(id);
        cout << "Library item " << id << " removed" << endl;
    }},

    {"EXIT", [] {
        cout << "Exiting program" << endl;
        should_exit = true;
    }}
};


int main() {
    string input = request_input<string>();
    bool success = run_command(input, COMMANDS);

    while ( !(should_exit || cin.eof()) ) {
        if (!success) {
            cout << "Command not recognised." << endl;
        }

        input = request_input<string>();
        success = run_command(input, COMMANDS);
    }
    delete LIBRARY;

    return 0;
}
