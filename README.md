<h1>CSC 2210 - Term Project</h1>
Group: Mia Rai, Rylan Otter, Henry Zimmer

<h1>About our Program</h1>
A library management system involves different types of materials, tracking borrowing records, and maintaining library information. We are proposing a Library Management System that involves the concepts of inheritance, polymorphism, and pointers.
The system will allow users to add, view, search, and manage different types of library materials such as books, audiobooks, movies, and textbooks.
<br>
Our program was designed for Librarians and school library staff, as well as book and movie collectors to track their own catalogs.
<br>
Supported operating systems include Windows, Mac, and Linux. We used MinGW and Apple Clang to compile our code.
<h2>Design</h2>
The design involves a base class called LibraryItem, and several derived classes, all being managed by a separate class called Library. An array in Library will store pointers to instances of the different derived classes. This uses polymorphism because the program can treat all items as LibraryItem objects while calling the correct derived class functions.
<h2>Functionality</h2>
Our program will be able to:
<ul>
  <li>Add different library items and store them using pointers</li>
  <li>Display information about library items</li>
  <li>Search for items by ID or title</li>
  <li>Delete items from the system</li>
</ul>
<h2>Known limitations</h2>
All commands must be typed in UPPERCASE and the dynamic memory usage is "delicate" and might be difficult to scale out if we were to add more types of items, like comic books or vinyl records.
