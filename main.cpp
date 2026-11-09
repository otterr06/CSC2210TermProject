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

static string request_input(const string& prompt = "Enter a command: ") {
    string input;
    cout << prompt;
    getline(cin, input);
    cout << endl;
    return input;
}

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
