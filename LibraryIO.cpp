//
// Created by zimmerh on 11/11/2026.
//

#include "LibraryIO.h"

LibraryIO::LibraryIO(Library *library) : library_{library}, commands_{generateCommands()} {}

void LibraryIO::start() const {
    string prompt = "Enter a command or type \"HELP\" to see command list: ";
    string input = request_input<string>(prompt);

    while (!(should_exit || cin.eof())) {
        const bool success = run_command(input);

        if (!success && !cin.eof()) {
            cout << "Command not recognised - type \"HELP\" to see command list" << endl;
        }

        if (!cin.eof() && !should_exit) {
            input = request_input<string>(prompt);
        }
    }
}

int LibraryIO::request_input_from_options(const string &prompt, const string options[], const int options_count) {
    string message = prompt;
    message.append("\n");

    for (int i = 0; i < options_count; i++) {
        message.append(to_string(i+1));
        message.append(":");
        message.append(options[i]);
        if (i < options_count - 1) {
            message.append(", ");
        }
    }
    message.append("\n");

    int num = request_input<int>(message);
    while ((num <= 0 || num > options_count) && !cin.eof()) {
        cout << "ERROR: input must be an integer between 1 and " << options_count << endl;
        num = request_input<int>(message);
    }

    return cin.eof() ? -1 : num-1;
}

int LibraryIO::request_id() {
    int id = request_input<int>("Enter an id: ");
    while (id <= 0 && !cin.eof()) {
        id = request_input<int>("Enter an id: ");
    }
    return id;
}

string LibraryIO::request_line(const string &prompt) {
    string input;

    cout << prompt;

    while (!cin.eof() && isspace(cin.peek()) && cin.peek() != '\n') {
        cin.ignore();
    }

    if (!cin.eof()) {
        getline(cin, input);
    }

    while (input.empty() && !cin.eof()) {
        cout << "Input must not be empty." << endl;
        cout << prompt;
        getline(cin, input);
    }

    return cin.eof() ? "" : input;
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

    while (!done && !cin.eof()) {
        done = true;
        switch (request_input_from_options("Search by ID or TITLE? ", allowed, 2)) {
            case 0: {
                const int id = request_id();
                library_->searchById(id);
                break;
            } case 1: {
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
T LibraryIO::request_input(const string& prompt, const string& fail_message) {
    T input;
    string line;
    stringstream ss;

    bool success = false;

    while (!success) {
        line = request_line(prompt);
        ss.clear();
        ss.str(line);

        if ((ss >> input) && ss.eof()) {
            success = true;
        } else {
            cout << fail_message << endl;
        }
    }

    return input;
}

template<typename T>
int LibraryIO::check_input(const T input, const T valid[], const int n_valid) {
    int idx = -1;

    for (int i = 0; i < n_valid && idx == -1; i++) {
        idx = valid[i] == input ? i : -1;
    }

    return idx;
}
template int LibraryIO::check_input<int>(
    const int input,
    const int valid[],
    const int n_valid
);

template int LibraryIO::check_input<string>(
    const string input,
    const string valid[],
    const int n_valid
);