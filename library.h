#pragma once
#include "book.h"
#include "reader.h"
#include <string>
#include <vector>
#include <unordered_map>

class Library{
    public:
        Library(); 
        ~Library(); 
        Library(const Library&) = delete; 

        Library& operator=(const Library&) = delete; 

        bool addBook(const std::string& id, const std::string& author, const std::string& title, 
                     const std::string& genre, unsigned int year, unsigned int pages);            
        bool removeBook(const std::string& bookId); 
        
        void displayBooks() const; 

        std::vector<Book> searchByTitle(const std::string& title) const; 
        std::vector<Book> searchByAuthor(const std::string& author) const; 
        std::vector<Book> searchByGenre(const std::string& genre) const; 

        bool registerReader(const std::string& id, const std::string& firstName, 
                            const std::string& lastName, const std::string& contact);
        bool unregisterReader(const std::string& readerId);
        void displayReaders() const; 
        
        bool borrowBook(const std::string& readerId, const std::string& bookId); 
        bool returnBook(const std::string& readerId, const std::string& bookId); 

    private: 
        std::unordered_map<std::string, Book> m_books;
        std::unordered_map<std::string, Reader> m_readers; 

        std::string formatDate(time_t time) const; 
        std::string getCurrentDate() const; 
        std::string calculateDueDate(unsigned int days) const; 
        std::string calculateBlockExpiry(unsigned int months) const; 
}; 