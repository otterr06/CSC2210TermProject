//
// Created by zimmerh on 11/11/2026.
//

#include "LibraryIO.h"

LibraryIO::LibraryIO(Library *library) : library_{library}, commands_{generateCommands()} {}

void LibraryIO::start() const {
    string input = request_input<string>("Enter a command: ");
    bool success = run_command(input);

    while ( !(should_exit || cin.eof()) ) {
        if (!success) {
            cout << "Command not recognised - type \"HELP\" to see command list" << endl;
        }

        input = request_input<string>("Enter a command: ");
        success = run_command(input);
    }
}

int LibraryIO::request_id() {
    int id = request_input<int>("Enter an id: ");
    while ((cin.fail() && !cin.eof()) || id <= 0) {
        cout << "invalid id" << endl;
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        id = request_input<int>("Enter an id: ");
    }
    return id;
}

string LibraryIO::request_line(const string &prompt) {
    string input;

    cout << prompt;
    getline(cin >> ws, input);

    while (input.empty()) {
        cout << "Input must not be empty" << endl;
        cout << prompt;
        getline(cin >> ws, input);
    }
    return input;
}

void LibraryIO::help() {
    cout << "LibraryIO commands: ADD, DISPLAY, SEARCH, REMOVE, EXIT, HELP" << endl;
}

map<string, function<void()>> LibraryIO::generateCommands() {
    return {
        {"ADD", [this] {add();}},
        {"DISPLAY", [this] {display();}},
        {"SEARCH", [this] {search();}},
        {"REMOVE", [this] {remove();}},
        {"EXIT", [this] {exit();}},
        {"HELP", [] {help();}}
    };
}

bool LibraryIO::run_command(const string &input) const {
    const auto cmd = commands_.find(input);
    const bool success = cmd != commands_.end();

    if (success) {
        cmd->second();
    }

    return success;
}

void LibraryIO::add() const {
    library_->addItem();
}

void LibraryIO::display() const {
    library_->displayAll();
}

void LibraryIO::search() const {
    const string allowed[2] = {"ID", "TITLE"};

    bool done = false;

    while (!done) {
        done = true;
        switch (check_input(request_input<string>("Search by ID or TITLE? "), allowed, 2)) {
            case 0: {
                const int id = request_id();
                library_->searchById(id);
                break;
            } case 1: {
                // clears leftover newline from cin >> operation
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                const string title = request_line("Enter a title: ");
                library_->searchByTitle(title);
                break;
            } default:
                done = false;
                cout << "Type \"ID\" or \"TITLE\"" << endl;
        }
    }
}

void LibraryIO::remove() const {
    int id{};
    id = request_id();
    library_->deleteItem(id);
}

void LibraryIO::exit() {
    cout << "Exiting program" << endl;
    should_exit = true;
}

template<typename T>
T LibraryIO::request_input(const string& prompt) {
    T input;
    cout << prompt;
    cin >> input;
    cout << endl;
    return input;
}

template<typename T>
int LibraryIO::check_input(const T input, const T valid[], const int n_valid) {
    int idx = -1;

    if (cin.good()) {
        for (int i = 0; i < n_valid && idx == -1; i++) {
            idx = valid[i] == input ? i : -1;
        }
    }

    return idx;
}
