#pragma once
#include <string>
#include <vector>

class Reader{
    public:
        Reader(); 
        Reader(const std::string& id, const std::string& firstName, const std::string& lastName, const std::string& contact); 
        Reader(const Reader& other); 
        ~Reader(); 

        Reader& operator=(const Reader& other); 

        std::string getId() const; 
        std::string getFirstName() const; 
        std::string getLastName() const; 
        std::string getContact() const; 
        std::string getBlockExpiry() const; 
        std::string getDueDate(const std::string& bookId) const;
        
        bool getIsRegistered() const; 
        bool getIsBlocked() const; 

        const std::vector<std::pair<std::string, std::string>>& getBorrowedBooks() const; 
        const std::vector<std::pair<std::string, std::string>>& getBorrowedHistory() const; 

        bool Register();
        bool unregister(); 

        bool borrowBook(const std::string& bookId, const std::string& dueDate); 
        bool returnBook(const std::string& bookId); 

        void block(const std::string& expiryDate); 
        void unblock(); 

        bool isBlockExpired(const std::string& currentDate) const; 

        void display() const; 


    private: 
        std::string m_id; 
        std::string m_firstName; 
        std::string m_lastName;  
        std::string m_contact; 

        bool m_isRegistered; 
        bool m_isBlocked; 

        std::string m_blockExpiry; 
        
        std::vector<std::pair<std::string, std::string>> m_borrowedBooks; 
        std::vector<std::pair<std::string, std::string>> m_borrowedHistory; 


}; 