
#include <gtest/gtest.h>

#include "LibraryItem.h"
#include "Book.h"
#include "Movie.h"
#include "Audiobook.h"
#include "Textbook.h"
#include "Library.h"
#include "LibraryIO.h"

#include <iostream>
#include <sstream>
#include <functional>
#include <stdexcept>
#include <climits>
#include <string>

using namespace std;

// HELPER METHODS
namespace {
    string captureOutput(
        const function<void()>& test,
        const string& input = "") {

        istringstream inputStream(input);
        ostringstream outputStream;

        streambuf* oldCin = cin.rdbuf();
        streambuf* oldCout = cout.rdbuf();
        ios::iostate oldState = cin.rdstate();

        cin.rdbuf(inputStream.rdbuf());
        cout.rdbuf(outputStream.rdbuf());
        cin.clear();

        try {
            test();
        } catch (...) {
            cin.rdbuf(oldCin);
            cout.rdbuf(oldCout);
            cin.clear(oldState);
            throw;
        }

        cin.rdbuf(oldCin);
        cout.rdbuf(oldCout);
        cin.clear(oldState);

        return outputStream.str();
    }
}

// LIBRARY ITEM TESTS
TEST(LibraryItemTests, NormalConditions) {
    LibraryItem item(1001, "C++ Basics", 2022);

    EXPECT_EQ(item.getId(), 1001);
    EXPECT_EQ(item.getTitle(), "C++ Basics");
    EXPECT_EQ(item.getYear(), 2022);

    string output = captureOutput([&]() {
        item.displayInfo();
    });

    EXPECT_EQ(output,
        "LIBRARY ITEM\n"
        "ID: 1001\n"
        "Title: C++ Basics\n"
        "Year: 2022\n");
}

TEST(LibraryItemTests, MinimumValues) {
    LibraryItem item(1, "A", 1);

    EXPECT_EQ(item.getId(), 1);
    EXPECT_EQ(item.getYear(), 1);
    EXPECT_EQ(item.getTitle(), "A");
}

TEST(LibraryItemTests, MaximumValues) {
    LibraryItem item(INT_MAX, "Maximum", INT_MAX);

    EXPECT_EQ(item.getId(), INT_MAX);
    EXPECT_EQ(item.getYear(), INT_MAX);
}

TEST(LibraryItemTests, InvalidValues) {
    EXPECT_THROW(
        LibraryItem(0, "Title", 2022),
        invalid_argument);

    EXPECT_THROW(
        LibraryItem(-1, "Title", 2022),
        invalid_argument);

    EXPECT_THROW(
        LibraryItem(1, "", 2022),
        invalid_argument);

    EXPECT_THROW(
        LibraryItem(1, "Title", 0),
        invalid_argument);

    EXPECT_THROW(
        LibraryItem(1, "Title", -1),
        invalid_argument);
}

// BOOK TESTS
TEST(BookTests, NormalConditions) {
    Book book(1002, "The Hobbit", 1937,
              "J.R.R. Tolkien", 310);

    EXPECT_EQ(book.getId(), 1002);
    EXPECT_EQ(book.getTitle(), "The Hobbit");
    EXPECT_EQ(book.getYear(), 1937);

    string output = captureOutput([&]() {
        book.displayInfo();
    });

    EXPECT_EQ(output,
        "Book ID: 1002\n"
        "Title: The Hobbit\n"
        "Year: 1937\n"
        "Author: J.R.R. Tolkien\n"
        "Pages: 310\n");
}

TEST(BookTests, MinimumValues) {
    Book book(1, "A", 1, "B", 1);

    string output = captureOutput([&]() {
        book.displayInfo();
    });

    EXPECT_NE(output.find("Pages: 1\n"),
              string::npos);
}

TEST(BookTests, InvalidInheritedValues) {
    EXPECT_THROW(
        Book(0, "Title", 2022, "Author", 100),
        invalid_argument);

    EXPECT_THROW(
        Book(-1, "Title", 2022, "Author", 100),
        invalid_argument);

    EXPECT_THROW(
        Book(1, "", 2022, "Author", 100),
        invalid_argument);

    EXPECT_THROW(
        Book(1, "Title", 0, "Author", 100),
        invalid_argument);

    EXPECT_THROW(
        Book(1, "Title", -1, "Author", 100),
        invalid_argument);
}

TEST(BookTests, InvalidAuthor) {
    EXPECT_THROW(
        Book(1, "Title", 2022, "", 100),
        invalid_argument);
}

TEST(BookTests, InvalidPages) {
    EXPECT_THROW(
        Book(1, "Title", 2022, "Author", 0),
        invalid_argument);

    EXPECT_THROW(
        Book(1, "Title", 2022, "Author", -1),
        invalid_argument);
}

// MOVIE TESTS
TEST(MovieTests, NormalConditions) {
    Movie movie(1003, "Toy Story", 1995,
                "John Lasseter", 81);

    EXPECT_EQ(movie.getId(), 1003);
    EXPECT_EQ(movie.getTitle(), "Toy Story");
    EXPECT_EQ(movie.getYear(), 1995);
    EXPECT_EQ(movie.getDirector(), "John Lasseter");
    EXPECT_EQ(movie.getDuration(), 81);

    string output = captureOutput([&]() {
        movie.displayInfo();
    });

    EXPECT_EQ(output,
        "MOVIE\n"
        "ID: 1003\n"
        "Title: Toy Story\n"
        "Year: 1995\n"
        "Director: John Lasseter\n"
        "Duration: 81 minutes\n");
}

TEST(MovieTests, MinimumValues) {
    Movie movie(1, "A", 1, "B", 1);

    EXPECT_EQ(movie.getDuration(), 1);
}

TEST(MovieTests, InvalidInheritedValues) {
    EXPECT_THROW(
        Movie(0, "Title", 2022, "Director", 90),
        invalid_argument);

    EXPECT_THROW(
        Movie(-1, "Title", 2022, "Director", 90),
        invalid_argument);

    EXPECT_THROW(
        Movie(1, "", 2022, "Director", 90),
        invalid_argument);

    EXPECT_THROW(
        Movie(1, "Title", 0, "Director", 90),
        invalid_argument);

    EXPECT_THROW(
        Movie(1, "Title", -1, "Director", 90),
        invalid_argument);
}

TEST(MovieTests, InvalidDirector) {
    EXPECT_THROW(
        Movie(1, "Title", 2022, "", 90),
        invalid_argument);
}

TEST(MovieTests, InvalidDuration) {
    EXPECT_THROW(
        Movie(1, "Title", 2022, "Director", 0),
        invalid_argument);

    EXPECT_THROW(
        Movie(1, "Title", 2022, "Director", -1),
        invalid_argument);
}

// AUDIOBOOK TESTS
TEST(AudiobookTests, NormalConditions) {
    Audiobook audio(1004, "The Hobbit", 1937,
                    "J.R.R. Tolkien", 310, 660,
                    "Andy Serkis");

    EXPECT_EQ(audio.getId(), 1004);
    EXPECT_EQ(audio.getTitle(), "The Hobbit");
    EXPECT_EQ(audio.getYear(), 1937);

    string output = captureOutput([&]() {
        audio.displayInfo();
    });

    EXPECT_EQ(output,
        "AUDIOBook ID: 1004\n"
        "Title: The Hobbit\n"
        "Year: 1937\n"
        "Author: J.R.R. Tolkien\n"
        "Pages: 310\n"
        "Duration: 660\n"
        "Narrator: Andy Serkis\n");
}

TEST(AudiobookTests, MinimumValues) {
    Audiobook audio(1, "A", 1, "B", 1, 1, "C");

    string output = captureOutput([&]() {
        audio.displayInfo();
    });

    EXPECT_NE(output.find("Duration: 1\n"),
              string::npos);

    EXPECT_NE(output.find("Pages: 1\n"),
              string::npos);
}

TEST(AudiobookTests, InvalidInheritedValues) {
    EXPECT_THROW(
        Audiobook(0, "Title", 2022,
                  "Author", 100, 60, "Narrator"),
        invalid_argument);

    EXPECT_THROW(
        Audiobook(-1, "Title", 2022,
                  "Author", 100, 60, "Narrator"),
        invalid_argument);

    EXPECT_THROW(
        Audiobook(1, "", 2022,
                  "Author", 100, 60, "Narrator"),
        invalid_argument);

    EXPECT_THROW(
        Audiobook(1, "Title", 0,
                  "Author", 100, 60, "Narrator"),
        invalid_argument);

    EXPECT_THROW(
        Audiobook(1, "Title", -1,
                  "Author", 100, 60, "Narrator"),
        invalid_argument);
}

TEST(AudiobookTests, InvalidAuthor) {
    EXPECT_THROW(
        Audiobook(1, "Title", 2022,
                  "", 100, 60, "Narrator"),
        invalid_argument);
}

TEST(AudiobookTests, InvalidPages) {
    EXPECT_THROW(
        Audiobook(1, "Title", 2022,
                  "Author", 0, 60, "Narrator"),
        invalid_argument);

    EXPECT_THROW(
        Audiobook(1, "Title", 2022,
                  "Author", -1, 60, "Narrator"),
        invalid_argument);
}

TEST(AudiobookTests, InvalidDuration) {
    EXPECT_THROW(
        Audiobook(1, "Title", 2022,
                  "Author", 100, 0, "Narrator"),
        invalid_argument);

    EXPECT_THROW(
        Audiobook(1, "Title", 2022,
                  "Author", 100, -1, "Narrator"),
        invalid_argument);
}

TEST(AudiobookTests, InvalidNarrator) {
    EXPECT_THROW(
        Audiobook(1, "Title", 2022,
                  "Author", 100, 60, ""),
        invalid_argument);
}

// TEXTBOOK TESTS
TEST(TextbookTests, NormalConditions) {
    Textbook book(1005, "Calculus", 2020,
                  "James Stewart", 1200,
                  "Mathematics", 9);

    EXPECT_EQ(book.getId(), 1005);
    EXPECT_EQ(book.getTitle(), "Calculus");
    EXPECT_EQ(book.getYear(), 2020);

    string output = captureOutput([&]() {
        book.displayInfo();
    });

    EXPECT_EQ(output,
        "TEXTBook ID: 1005\n"
        "Title: Calculus\n"
        "Year: 2020\n"
        "Author: James Stewart\n"
        "Pages: 1200\n"
        "Subject: Mathematics\n"
        "Edition: 9\n");
}

TEST(TextbookTests, MinimumValues) {
    Textbook book(1, "A", 1, "B", 1, "C", 1);

    string output = captureOutput([&]() {
        book.displayInfo();
    });

    EXPECT_NE(output.find("Edition: 1\n"),
              string::npos);

    EXPECT_NE(output.find("Pages: 1\n"),
              string::npos);
}

TEST(TextbookTests, InvalidInheritedValues) {
    EXPECT_THROW(
        Textbook(0, "Title", 2022,
                 "Author", 100, "Math", 1),
        invalid_argument);

    EXPECT_THROW(
        Textbook(-1, "Title", 2022,
                 "Author", 100, "Math", 1),
        invalid_argument);

    EXPECT_THROW(
        Textbook(1, "", 2022,
                 "Author", 100, "Math", 1),
        invalid_argument);

    EXPECT_THROW(
        Textbook(1, "Title", 0,
                 "Author", 100, "Math", 1),
        invalid_argument);

    EXPECT_THROW(
        Textbook(1, "Title", -1,
                 "Author", 100, "Math", 1),
        invalid_argument);
}

TEST(TextbookTests, InvalidAuthor) {
    EXPECT_THROW(
        Textbook(1, "Title", 2022,
                 "", 100, "Math", 1),
        invalid_argument);
}

TEST(TextbookTests, InvalidPages) {
    EXPECT_THROW(
        Textbook(1, "Title", 2022,
                 "Author", 0, "Math", 1),
        invalid_argument);

    EXPECT_THROW(
        Textbook(1, "Title", 2022,
                 "Author", -1, "Math", 1),
        invalid_argument);
}

TEST(TextbookTests, InvalidSubject) {
    EXPECT_THROW(
        Textbook(1, "Title", 2022,
                 "Author", 100, "", 1),
        invalid_argument);
}

TEST(TextbookTests, InvalidEdition) {
    EXPECT_THROW(
        Textbook(1, "Title", 2022,
                 "Author", 100, "Math", 0),
        invalid_argument);

    EXPECT_THROW(
        Textbook(1, "Title", 2022,
                 "Author", 100, "Math", -1),
        invalid_argument);
}

// LIBRARY TEST FIXTURE
class LibraryTests : public testing::Test {
protected:
    Library library;

    string addItem(int id, const string& title) {
        string input = "LIBRARY_ITEM\n"
                     + to_string(id) + "\n"
                     + title + "\n"
                     + to_string(id) + "\n";

        return captureOutput([&]() {
            library.addItem();
        }, input);
    }

    void fillLibrary() {
        for (int i = 1; i <= 10; i++) {
            addItem(i, "Item" + to_string(i));
        }
    }
};

// LIBRARY TESTS
TEST_F(LibraryTests, EmptyLibrary) {
    string output = captureOutput([&]() {
        library.displayAll();
    });

    EXPECT_EQ(output, "Library is empty.\n");

    EXPECT_FALSE(library.idExists(1));

    output = captureOutput([&]() {
        library.searchById(1);
    });

    EXPECT_EQ(output, "Item not found!\n");

    output = captureOutput([&]() {
        library.searchByTitle("Missing");
    });

    EXPECT_EQ(output, "Item not found!\n");

    output = captureOutput([&]() {
        library.deleteItem(1);
    });

    EXPECT_EQ(output, "Item not found!\n");
}

TEST_F(LibraryTests, AddItem) {
    string output = addItem(1, "First");

    EXPECT_TRUE(library.idExists(1));

    EXPECT_NE(
        output.find("Item added successfully!"),
        string::npos);
}

TEST_F(LibraryTests, SearchExistingItems) {
    addItem(1, "First");

    string output = captureOutput([&]() {
        library.searchById(1);
    });

    EXPECT_NE(output.find("Item found:"),
              string::npos);

    output = captureOutput([&]() {
        library.searchByTitle("First");
    });

    EXPECT_NE(output.find("Item found:"),
              string::npos);
}

TEST_F(LibraryTests, DisplayItems) {
    addItem(1, "First");

    string output = captureOutput([&]() {
        library.displayAll();
    });

    EXPECT_NE(output.find("Title: First"),
              string::npos);
}

TEST_F(LibraryTests, SearchMissingItems) {
    addItem(1, "First");

    EXPECT_FALSE(library.idExists(999));

    string output = captureOutput([&]() {
        library.searchById(999);
    });

    EXPECT_EQ(output, "Item not found!\n");

    output = captureOutput([&]() {
        library.searchByTitle("Missing");
    });

    EXPECT_EQ(output, "Item not found!\n");

    output = captureOutput([&]() {
        library.searchByTitle("");
    });

    EXPECT_EQ(output, "Item not found!\n");
}

TEST_F(LibraryTests, DeleteItem) {
    addItem(1, "First");

    string output = captureOutput([&]() {
        library.deleteItem(1);
    });

    EXPECT_EQ(output,
              "Item deleted successfully!\n");

    EXPECT_FALSE(library.idExists(1));
}

TEST_F(LibraryTests, DeleteSameItemTwice) {
    addItem(1, "First");

    captureOutput([&]() {
        library.deleteItem(1);
    });

    string output = captureOutput([&]() {
        library.deleteItem(1);
    });

    EXPECT_EQ(output, "Item not found!\n");
}

TEST_F(LibraryTests, MaximumCapacity) {
    fillLibrary();

    bool allExist = true;

    for (int i = 1; i <= 10; i++) {
        if (!library.idExists(i)) {
            allExist = false;
        }
    }

    EXPECT_TRUE(allExist);

    string output = captureOutput([&]() {
        library.addItem();
    });

    EXPECT_EQ(output, "Library is full!\n");
}

TEST_F(LibraryTests, DeleteMiddleItem) {
    fillLibrary();

    captureOutput([&]() {
        library.deleteItem(5);
    });

    EXPECT_FALSE(library.idExists(5));

    EXPECT_TRUE(
        library.idExists(4) &&
        library.idExists(6) &&
        library.idExists(10));
}

TEST_F(LibraryTests, ReuseFreedSlot) {
    fillLibrary();

    captureOutput([&]() {
        library.deleteItem(5);
    });

    addItem(11, "Replacement");

    EXPECT_TRUE(library.idExists(11));
}

TEST_F(LibraryTests, RejectDuplicateId) {
    addItem(1, "First");
    addItem(1, "Duplicate");

    captureOutput([&]() {
        library.deleteItem(1);
    });

    EXPECT_FALSE(library.idExists(1));
}

// LIBRARY IO TESTS
TEST(LibraryIOTests, ValidIntegerInput) {
    int number = 0;

    captureOutput([&]() {
        number = LibraryIO::request_input<int>(
            "Enter a number: ");
    }, "42\n");

    EXPECT_EQ(number, 42);
}

TEST(LibraryIOTests, ValidStringInput) {
    string input;

    captureOutput([&]() {
        input = LibraryIO::request_input<string>(
            "Enter a command: ");
    }, "HELP\n");

    EXPECT_EQ(input, "HELP");
}

TEST(LibraryIOTests, ValidId) {
    int id = 0;

    captureOutput([&]() {
        id = LibraryIO::request_id();
    }, "1001\n");

    EXPECT_EQ(id, 1001);
}

TEST(LibraryIOTests, MinimumId) {
    int id = 0;

    captureOutput([&]() {
        id = LibraryIO::request_id();
    }, "1\n");

    EXPECT_EQ(id, 1);
}

TEST(LibraryIOTests, RejectZeroId) {
    int id = 0;

    captureOutput([&]() {
        id = LibraryIO::request_id();
    }, "0\n1\n");

    EXPECT_EQ(id, 1);
}

TEST(LibraryIOTests, RejectNegativeId) {
    int id = 0;

    captureOutput([&]() {
        id = LibraryIO::request_id();
    }, "-5\n10\n");

    EXPECT_EQ(id, 10);
}

TEST(LibraryIOTests, RejectNonnumericId) {
    int id = 0;

    captureOutput([&]() {
        id = LibraryIO::request_id();
    }, "abc\n15\n");

    EXPECT_EQ(id, 15);
}

TEST(LibraryIOTests, LineContainingSpaces) {
    string input;

    captureOutput([&]() {
        input = LibraryIO::request_line(
            "Enter a title: ");
    }, "The Lord of the Rings\n");

    EXPECT_EQ(input, "The Lord of the Rings");
}

TEST(LibraryIOTests, SkipEmptyLines) {
    string input;

    captureOutput([&]() {
        input = LibraryIO::request_line(
            "Enter a title: ");
    }, "\n\nValid Title\n");

    EXPECT_EQ(input, "Valid Title");
}

TEST(LibraryIOTests, IgnoreLeadingWhitespace) {
    string input;

    captureOutput([&]() {
        input = LibraryIO::request_line(
            "Enter a title: ");
    }, "    Valid Title\n");

    EXPECT_EQ(input, "Valid Title");
}

TEST(LibraryIOTests, ValidCommands) {
    const string valid[] = {
        "ADD", "DISPLAY", "EXIT"
    };

    int result = -1;

    captureOutput([&]() {
        result = LibraryIO::check_input(
            string("ADD"), valid, 3);
    });

    EXPECT_EQ(result, 0);

    captureOutput([&]() {
        result = LibraryIO::check_input(
            string("DISPLAY"), valid, 3);
    });

    EXPECT_EQ(result, 1);

    captureOutput([&]() {
        result = LibraryIO::check_input(
            string("EXIT"), valid, 3);
    });

    EXPECT_EQ(result, 2);
}

TEST(LibraryIOTests, InvalidCommands) {
    const string valid[] = {
        "ADD", "DISPLAY", "EXIT"
    };

    int result = 0;

    captureOutput([&]() {
        result = LibraryIO::check_input(
            string("INVALID"), valid, 3);
    });

    EXPECT_EQ(result, -1);

    captureOutput([&]() {
        result = LibraryIO::check_input(
            string(""), valid, 3);
    });

    EXPECT_EQ(result, -1);

    captureOutput([&]() {
        result = LibraryIO::check_input(
            string("add"), valid, 3);
    });

    EXPECT_EQ(result, -1);

    captureOutput([&]() {
        result = LibraryIO::check_input(
            string("ADD"), valid, 0);
    });

    EXPECT_EQ(result, -1);
}

TEST(LibraryIOTests, HelpOutput) {
    string output = captureOutput([]() {
        LibraryIO::help();
    });

    EXPECT_EQ(output,
        "LibraryIO commands: ADD, DISPLAY, "
        "SEARCH, REMOVE, EXIT, HELP\n");
}

TEST(LibraryIOTests, CommandLoop) {
    Library library;
    LibraryIO io(&library);

    string output = captureOutput([&]() {
        io.start();
    }, "HELP\nDISPLAY\nINVALID\nEXIT\n");

    EXPECT_NE(output.find("LibraryIO commands:"),
              string::npos);

    EXPECT_NE(output.find("Library is empty."),
              string::npos);

    EXPECT_NE(output.find("Command not recognised"),
              string::npos);

    EXPECT_NE(output.find("Exiting program"),
              string::npos);
}
