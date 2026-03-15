#include "reader.h"
#include <iostream>
#include <algorithm> 

Reader :: Reader() : m_id("UNKNOWN-000"), 
                     m_firstName("Unknown"), 
                     m_lastName("Unknown"), 
                     m_contact("Unknown"), 
                     m_isRegistered(false), 
                     m_isBlocked(false), 
                     m_blockExpiry("0000-00-00"){}

Reader :: Reader(const std::string& id, const std::string& firstName, const std::string& lastName, const std::string& contact) 
        : m_id(id.empty() ? "UNKNOWN-000" : id), 
          m_firstName(firstName.empty() ? "Unknown" : firstName), 
          m_lastName(lastName.empty() ? "Unknown" : lastName), 
          m_contact(contact.empty() ? "Unknown" : contact), 
          m_isRegistered(false), 
          m_isBlocked(false), 
          m_blockExpiry("0000-00-00"){}


Reader :: Reader(const Reader& other) : m_id(other.m_id), 
                                        m_firstName(other.m_firstName), 
                                        m_lastName(other.m_lastName), 
                                        m_contact(other.m_contact), 
                                        m_isRegistered(other.m_isRegistered),
                                        m_isBlocked(other.m_isBlocked), 
                                        m_blockExpiry(other.m_blockExpiry), 
                                        m_borrowedBooks(other.m_borrowedBooks),
                                        m_borrowedHistory(other.m_borrowedHistory){}
                                    
Reader& Reader :: operator=(const Reader& other){
    if(this != &other){
        m_id = other.m_id; 
        m_firstName = other.m_firstName;  
        m_lastName = other.m_lastName; 
        m_contact = other.m_contact; 
        m_isRegistered = other.m_isRegistered;
        m_isBlocked = other.m_isBlocked; 
        m_blockExpiry = other.m_blockExpiry; 
        m_borrowedBooks = other.m_borrowedBooks;
        m_borrowedHistory = other.m_borrowedHistory;
    }

    return *this; 
}

Reader :: ~Reader(){}

std::string Reader :: getId() const{ return m_id; } 

std::string Reader :: getFirstName() const{ return m_firstName; }

std::string Reader :: getLastName() const{ return m_lastName; }

std::string Reader :: getContact() const{ return m_contact; } 

std::string Reader :: getBlockExpiry() const{ return m_blockExpiry; } 
        
bool Reader :: getIsRegistered() const{ return m_isRegistered; } 
        
bool Reader :: getIsBlocked() const{ return m_isBlocked; }

const std::vector<std::pair<std::string, std::string>>& Reader :: getBorrowedBooks() const{ return m_borrowedBooks; }
        
const std::vector<std::pair<std::string, std::string>>& Reader :: getBorrowedHistory() const{ return m_borrowedHistory; }

std::string Reader :: getDueDate(const std::string& bookId) const{
    auto it = std::find_if(m_borrowedBooks.begin(), m_borrowedBooks.end(),
        [&bookId](const std::pair<std::string, std::string>& p){
            return p.first == bookId;
        });
    
    if(it == m_borrowedBooks.end()) return "0000-00-00";
    return it->second;
}

bool Reader :: Register() { 
    if(m_isRegistered) return false; 

    m_isRegistered = true; 
    return true; 
}

bool Reader :: unregister(){
    if(m_borrowedBooks.empty()){
        m_isRegistered = false;
        m_contact = "Unknown";
        m_blockExpiry = "0000-00-00";
        m_isBlocked = false;
        m_borrowedHistory.clear();
        
        return true;
    }

    return false;
}

bool Reader :: borrowBook(const std::string& bookId, const std::string& dueDate){
    auto it = std::find_if(m_borrowedBooks.begin(), m_borrowedBooks.end(), [&bookId](const std::pair<std::string, std::string>& p){
        return p.first == bookId; 
    }); 

    if(it != m_borrowedBooks.end()) return false; 

    m_borrowedBooks.push_back(std::make_pair(bookId, dueDate)); 
    m_borrowedHistory.push_back(std::make_pair(bookId, dueDate)); 

    return true; 
}

bool Reader :: returnBook(const std::string& bookId){
    auto it = std::find_if(m_borrowedBooks.begin(), m_borrowedBooks.end(), [&bookId](const std::pair<std::string, std::string>& p){
        return p.first == bookId; 
    }); 

    if(it == m_borrowedBooks.end()) return false; 
    
    m_borrowedBooks.erase(it); 
    return true; 
}

void Reader :: block(const std::string& expiryDate){
    m_isBlocked = true; 
    m_blockExpiry = expiryDate; 
}

void Reader :: unblock(){
    m_isBlocked = false; 
    m_blockExpiry = "0000-00-00"; 
}

bool Reader :: isBlockExpired(const std::string& currentDate) const{
    return currentDate >= m_blockExpiry; 
}

void Reader :: display() const{
    std::cout << "Reader's details" << std::endl; 
    std::cout << "Reader's ID: " << m_id << std::endl; 
    std::cout << "Reader's Full Name: " << m_firstName << " " << m_lastName << std::endl; 
    std::cout << "Reader's contact: " << m_contact << std::endl; 
    std::cout << "Registered: " << (m_isRegistered ? "YES" : "NO") << std::endl; 
    std::cout << "Blocked: " << (m_isBlocked ? "YES" : "NO") << std::endl; 
    if(m_isBlocked) 
        std::cout << "Expiry Date: " << m_blockExpiry << std::endl; 

    if(!m_borrowedBooks.empty()){
        std::cout << "Borrowed Books" << std::endl; 
        for(const auto& pair : m_borrowedBooks)
            std::cout << pair.first << " due: " << pair.second << std::endl; 
    }

}