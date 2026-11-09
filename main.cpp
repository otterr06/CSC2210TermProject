//
// Created by zimmerh on 11/6/2026.
//

#include <functional>
#include <iostream>
#include <string>
#include <map>

#include "Library.h"
using namespace std;

static const auto LIBRARY = new Library();
static bool should_exit = false;

/**
 * Uses std::cin to request input from user.
 *
 * @param prompt Text to be displayed upon requesting input
 * @return user input
 */
static string request_input(const string& prompt = "Enter a command: ") {
    string input;
    cout << prompt;
    getline(cin, input);
    cout << endl;
    return input;
}

/**
 * Maps command words to their associated functions
 */
static const map<string, function<void(string)>> COMMANDS {
    {"ADD", [](const string &s) {
        cout << s << endl;
    }},
    {"DISPLAY", [](const string &s) {
        LIBRARY->displayAll();
        cout << "All items displayed (input: \"" << s << "\" was discarded)" << endl;
    }},
    {"SEARCH", [](const string &s) {
        cout << s << endl;
    }},
    {"REMOVE", [](const string &s) {
        cout << s << endl;
    }},
    {"EXIT", [](const string &s) {
        should_exit = true;
    }}
};

/**
 * Runs a command based on passed in input. The first word in input selects the command,
 * every part of user input after the command word is passed in as an argument to the command.
 *
 * @param input user input
 * @return true if a command is executed, false if otherwise
 */
static bool run_command(const string & input) {
    const int space_idx = input.find(' ');

    const string key = input.substr(0, space_idx);
    const string args = space_idx < input.length() ? input.substr(space_idx + 1) : "";

    const auto cmd = COMMANDS.find(key);
    const bool success = cmd != COMMANDS.end();

    if (success) {
        cmd->second(args);
    }

    return success;
}

int main() {
    string input = request_input();
    bool success = run_command(input);

    while ( !(should_exit || cin.eof()) ) {
        if (!success) {
            cout << "Command not recognised." << endl;
        }

        input = request_input();
        success = run_command(input);
    }
    delete LIBRARY;

    return 0;
}
