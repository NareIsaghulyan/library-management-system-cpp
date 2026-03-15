#include "library.h"
#include <iostream>
#include <ctime>
#include <cstdio>

Library :: Library() {}

Library :: ~Library() {}

std::string Library :: formatDate(time_t time) const{
    tm* date = localtime(&time); 

    char dateStr[11]; 
    sprintf(dateStr, "%04d-%02d-%02d", date->tm_year + 1900, date->tm_mon + 1, date->tm_mday); 

    return std::string(dateStr); 
}

std::string Library :: getCurrentDate() const{
    return formatDate(time(0)); 
}

std::string Library :: calculateDueDate(unsigned int days) const{
    return formatDate(time(0) + days * 86400); 

}

std::string Library :: calculateBlockExpiry(unsigned int months) const{
    return formatDate(time(0) + months * 30 * 86400); 
}

bool Library :: addBook(const std::string& id, const std::string& author, const std::string& title, 
                     const std::string& genre, unsigned int year, unsigned int pages){

    if(m_books.find(id) != m_books.end()) return false; 

    m_books[id] = Book(id, author, title, genre, year, pages); 
    return true; 
    
}

bool Library :: removeBook(const std::string& bookId){
    if(m_books.find(bookId) == m_books.end()) return false; 
    if(!m_books[bookId].getIsAvailable()) return false; 

    m_books.erase(bookId); 
    return true; 
}

bool Library :: registerReader(const std::string& id, const std::string& firstName, 
                            const std::string& lastName, const std::string& contact){

    if(m_readers.find(id) != m_readers.end()) return false; 

    m_readers[id] = Reader(id, firstName, lastName, contact);
    m_readers[id].Register();  
    return true;                        
}

bool Library :: unregisterReader(const std::string& readerId){
    if(m_readers.find(readerId) == m_readers.end()) return false; 
    if(!m_readers[readerId].unregister()) return false;
    m_readers.erase(readerId); 
    return true; 
}

bool Library :: borrowBook(const std::string& readerId, const std::string& bookId){
    if(m_readers.find(readerId) == m_readers.end()) return false; 
    if(m_books.find(bookId) == m_books.end()) return false; 
    if(!m_books[bookId].getIsAvailable()) return false; 

    if(m_readers[readerId].getIsBlocked()){
        if(m_readers[readerId].isBlockExpired(getCurrentDate())){
            m_readers[readerId].unblock(); 
        }else{
            return false; 
        }
    }

    std::string dueDate = calculateDueDate(14); 
    m_readers[readerId].borrowBook(bookId, dueDate); 
    m_books[bookId].setAvailable(false); 

    return true; 
}

bool Library :: returnBook(const std::string& readerId, const std::string& bookId){
    if(m_readers.find(readerId) == m_readers.end()) return false; 
    if(m_books.find(bookId) == m_books.end()) return false; 

    std::string dueDate = m_readers[readerId].getDueDate(bookId);

    if(!m_readers[readerId].returnBook(bookId)) return false; 

    if(getCurrentDate() > dueDate)
        m_readers[readerId].block(calculateBlockExpiry(1));
    
    m_books[bookId].setAvailable(true);

    return true;
}

void Library :: displayBooks() const{
    std::cout << "All Books" << std::endl; 
    for(const auto& pair : m_books) 
        pair.second.display();
}

void Library :: displayReaders() const{
    std::cout << "All Readers" << std::endl; 
    for(const auto& pair : m_readers) 
        pair.second.display();
}

std::vector<Book> Library :: searchByTitle(const std::string& title) const{
    std::vector<Book> results;
    for(const auto& pair : m_books) 
        if(pair.second.getTitle() == title)
            results.push_back(pair.second);

    return results;
}

std::vector<Book> Library :: searchByAuthor(const std::string& author) const{
    std::vector<Book> results;
    for(const auto& pair : m_books) 
        if(pair.second.getAuthor() == author)
            results.push_back(pair.second);
            
    return results;
}

std::vector<Book> Library :: searchByGenre(const std::string& genre) const{
    std::vector<Book> results;
    for(const auto& pair : m_books) 
        if(pair.second.getGenre() == genre)
            results.push_back(pair.second);
            
    return results;
}