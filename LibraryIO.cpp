//
// Created by zimmerh on 11/11/2026.
//

#include "LibraryIO.h"

LibraryIO::LibraryIO(Library *library) : library_{library}, commands_{generateCommands()}{
}

void LibraryIO::start() {
    string input = request_input<string>();
    bool success = run_command(input);

    while ( !(should_exit || cin.eof()) ) {
        if (!success) {
            cout << "Command not recognised." << endl;
        }

        input = request_input<string>();
        success = run_command(input);
    }
}

int LibraryIO::request_id() {
    int id = request_input<int>("Enter an id: ");
    while (cin.fail() && !cin.eof()) {
        cout << "invalid id" << endl;
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        id = request_input<int>("Enter an id: ");
    }
    return id;
}

map<string, function<void()>> LibraryIO::generateCommands() {
    return {
        {"ADD", [this] {add();}},
        {"DISPLAY", [this] {display();}},
        {"SEARCH", [this] {search();}},
        {"REMOVE", [this] {remove();}},
        {"EXIT", [this] {exit();}}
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

void LibraryIO::add() { // TODO
    cout << "adding..." << endl;
    cout << "Item added to library" << endl;
}

void LibraryIO::display() const {
    cout << "displaying..." << endl;
    library_->displayAll();
    cout << "All LibraryItems displayed" << endl;
}

void LibraryIO::search() const { // TODO: display the found LibraryItem
    string input = request_input<string>("Search by id or title? ");
    const string allowed[2] = {"ID", "TITLE"};
    while (!check_input(input, allowed, 2)) {
        input = request_input<string>("Type \"ID\" or \"Title\": ");
    }

    cout << "searching..." << endl;

    if (input == "ID") {
        const int id = request_id();
        library_->searchById(id);
    } else if (input == "TITLE") {
        const string title = request_input<string>("Enter a title: ");
        library_->searchByTitle(title);
    }

    cout << "Library item displayed" << endl;
}

void LibraryIO::remove() const {
    int id{};
    id = request_id();
    cout << "removing..." << endl;
    library_->deleteItem(id);
    cout << "Library item " << id << " removed" << endl;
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
bool LibraryIO::check_input(T input, const T valid[], const int n_valid) {
    bool bad_input = true;

    if (cin.good()) {
        for (int i = 0; bad_input && i < n_valid; i++) {
            bad_input = valid[i] == input;
        }
    }

    return bad_input;
}
