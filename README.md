# Library Management System

A terminal-based Library Management System written in C++ as a personal project 
to demonstrate object-oriented programming skills.

## Features
- Add and remove books
- Register and unregister readers
- Borrow and return books with due date
- Reader blocking if book is not returned on time
- Search books by title, author, or genre
- Display all books and readers

## C++ Concepts Used
- Object-oriented programming 
- STL containers: `std::unordered_map`, `std::vector`, `std::pair`
- Lambda functions 
- Initializer lists
- Copy Constructors and Assignment Operators
- Const Member Functions

## Project Structure
- `book.h / book.cpp` — Book class with all book data and operations
- `reader.h / reader.cpp` — Reader class with borrow history and block system
- `library.h / library.cpp` — Library class managing all books and readers
- `main.cpp` — Entry point and user menu

## How to Build
Requires g++ compiler.
```bash
g++ main.cpp book.cpp reader.cpp library.cpp -o library
./library
```

## Future Plans
- Admin and reader role separation with login system
- Password-protected admin account
- Persistent data storage (save/load from file)
- Improved search with partial matching
- User account with personal reading history
- Total pages read tracker per reader
- GUI interface