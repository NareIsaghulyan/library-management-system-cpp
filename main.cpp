#include "library.h"
#include <iostream>
#include <string>

int main(){
    Library lib;

    lib.addBook("CPP-001", "Bjarne Stroustrup", "The C++ Programming Language", "Programming", 2013, 1376);
    lib.addBook("CPP-002", "Scott Meyers", "Effective C++", "Programming", 2005, 320);
    lib.addBook("ALGO-001", "Thomas Cormen", "Introduction to Algorithms", "Computer Science", 2009, 1292);
    lib.addBook("FIC-001", "J.R.R. Tolkien", "The Hobbit", "Fantasy", 1937, 310);

    lib.registerReader("R001", "testname1", "testlname1", "test1@email.com");
    lib.registerReader("R002", "testname2", "testlname2", "test2@email.com");

    int choice;
    do{
        std::cout << "Library" << std::endl;
        std::cout << "1. Display all books" << std::endl;
        std::cout << "2. Display all readers" << std::endl;
        std::cout << "3. Borrow a book" << std::endl;
        std::cout << "4. Return a book" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << "Choice: ";
        std::cin >> choice;

        std::string readerId, bookId;

        switch(choice){
            case 1:
                lib.displayBooks();
                break;
            case 2:
                lib.displayReaders();
                break;
            case 3:
                std::cout << "Reader ID: "; std::cin >> readerId;
                std::cout << "Book ID: "; std::cin >> bookId;
                if(lib.borrowBook(readerId, bookId))
                    std::cout << "Borrowed successfully." << std::endl;
                else
                    std::cout << "Failed." << std::endl;
                break;
            case 4:
                std::cout << "Reader ID: "; std::cin >> readerId;
                std::cout << "Book ID: "; std::cin >> bookId;
                if(lib.returnBook(readerId, bookId))
                    std::cout << "Returned successfully." << std::endl;
                else
                    std::cout << "Failed." << std::endl;
                break;
            case 0:
                std::cout << "Goodbye!" << std::endl;
                break;
            default:
                std::cout << "Invalid." << std::endl;
        }
    }while(choice != 0);

    return 0;
}