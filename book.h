#pragma once 
#include <string>

class Book{
    public:
        Book(); 
        Book(const std::string& id, const std::string& author, const std::string& title, const std::string& genre, 
             unsigned int year, unsigned int pages); 
        Book(const Book& other); 

        ~Book(); 

        Book& operator= (const Book& other); 

        std::string getId() const; 
        std::string getAuthor() const; 
        std::string getTitle() const; 
        std::string getGenre() const; 

        unsigned int getYear() const; 
        unsigned int getPages() const; 

        bool getIsAvailable() const; 

        void setAvailable(bool status); 
        void display() const; 

    private: 
        std::string m_id; 
        std::string m_author; 
        std::string m_title; 
        std::string m_genre; 

        unsigned int m_year; 
        unsigned int m_pages; 

        bool m_isAvailable; 
        
}; 