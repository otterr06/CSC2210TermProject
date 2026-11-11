//
// Created by zimmerh on 11/6/2026.
//

#include <iostream>

#include "Library.h"
#include "LibraryIO.h"

using namespace std;


int main() {
    Library library = Library();
    LibraryIO libraryIO = LibraryIO(&library);

    libraryIO.start();

    return 0;
}
