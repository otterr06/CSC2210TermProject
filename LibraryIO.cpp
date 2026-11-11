//
// Created by zimmerh on 11/11/2026.
//

#include "LibraryIO.h"

LibraryIO::LibraryIO(Library *library) : commands_{generateCommands(library)}{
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

map<string, function<void()>> LibraryIO::generateCommands(Library *library) {
    return {
        {"ADD", [] { // TODO
            cout << "adding..." << endl;
            cout << "Item added to library" << endl;
        }},

        {"DISPLAY", [library] {
            cout << "displaying..." << endl;
            library->displayAll();
            cout << "All LibraryItems displayed" << endl;
        }},

        {"SEARCH", [library] { // TODO: display the found LibraryItem
            const int id = request_input<int>("Enter an id or title: ");
            string input;
            cout << "searching..." << endl;
            if (cin.good()) {
                library->searchById(id);
                input = to_string(id);
            } else {
                cin.clear();
                cin >> input;
                library->searchByTitle(input);
            }
            cout << "Library item " << input << " displayed" << endl;
        }},

        {"REMOVE", [library] {
            int id{};
            id = request_input<int>("Enter an id: ");
            while (cin.fail()) {
                cout << "invalid id" << endl;
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                id = request_input<int>("Enter an id: ");
            }

            cout << "removing..." << endl;
            library->deleteItem(id);
            cout << "Library item " << id << " removed" << endl;
        }},

        {"EXIT", [this] {
            cout << "Exiting program" << endl;
            should_exit = true;
        }}
    };
}

bool LibraryIO::run_command(const string &input) {
    const auto cmd = commands_.find(input);
    const bool success = cmd != commands_.end();

    if (success) {
        cmd->second();
    }

    return success;
}

template<typename T>
T LibraryIO::request_input(const string& prompt) {
    T input;
    cout << prompt;
    cin >> input;
    cout << endl;
    return input;
}
