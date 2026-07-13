# Library Management System (C++)

A console-based Library Management System built with **C++**, demonstrating **OOP** and **Data Structures & Algorithms (DSA)**.

## Concepts demonstrated
- **OOP**: `Book`, `Member`, and `Library` classes with encapsulated data and behavior.
- **DSA**:
  - Custom **singly linked list** stores book records (insert at head = O(1)).
  - **Hash table** (`unordered_map`) indexes books by ISBN for O(1) average-time lookup during issue/return/search, instead of scanning the whole list.
- **File Handling**: data is automatically saved to `books.txt` and `members.txt` on exit, and reloaded on the next run — so your library data persists between sessions.

## How to compile and run

```bash
g++ -std=c++17 -Wall -o library_management library_management.cpp
./library_management
```

On Windows (with MinGW):
```bash
g++ -std=c++17 -Wall -o library_management.exe library_management.cpp
library_management.exe
```

## Features (menu-driven)
1. Add Book
2. Remove Book
3. Display All Books
4. Search Book (by title or author keyword)
5. Register Member
6. Display All Members
7. Issue Book (to a registered member)
8. Return Book
0. Exit (auto-saves data)

## Sample workflow
1. Add a book (ISBN, Title, Author)
2. Register a member (ID, Name)
3. Issue the book to that member
4. Display all books — status shows "Issued (to: <member id>)"
5. Return the book — status goes back to "Available"

## Files
- `library_management.cpp` — full source code
- `books.txt` — auto-generated, stores book records
- `members.txt` — auto-generated, stores member records

## Possible extensions (good talking points for interviews)
- Replace linear removal with a doubly linked list for O(1) deletion given a node pointer.
- Add due dates and fine calculation for late returns.
- Add binary search on a sorted array/vector as an alternative index and compare performance to the hash table.
