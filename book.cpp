#include "book.h"
#include <iostream>

Book :: Book() : m_id("UNKNOWN-000"), 
                 m_author("Unknown"), 
                 m_title("Unknown"), 
                 m_genre("Unknown"), 
                 m_year(0), 
                 m_pages(0), 
                 m_isAvailable(true){}

Book :: Book(const std::string& id, const std::string& author, const std::string& title, const std::string& genre, 
     unsigned int year, unsigned int pages) 
     : m_id(id.empty() ? "UNKNOWN-000" : id), 
       m_author(author.empty() ? "Unknown" : author), 
       m_title(title.empty() ? "Unknown" : title), 
       m_genre(genre.empty() ? "Unknown" : genre), 
       m_year(year), 
       m_pages(pages), 
       m_isAvailable(true){}

Book :: Book(const Book& other) : m_id(other.m_id),
                                  m_author(other.m_author), 
                                  m_title(other.m_title), 
                                  m_genre(other.m_genre), 
                                  m_year(other.m_year), 
                                  m_pages(other.m_pages), 
                                  m_isAvailable(other.m_isAvailable){}


Book :: ~Book(){}

Book& Book :: operator= (const Book& other){
    if(this != &other){
        m_id = other.m_id; 
        m_author = other.m_author; 
        m_title = other.m_title; 
        m_genre = other.m_genre; 
        m_year =  other.m_year; 
        m_pages = other.m_pages; 
        m_isAvailable = other.m_isAvailable; 
       }

    return *this; 
}

std::string Book :: getId() const{ return m_id; }

std::string Book :: getAuthor() const{ return m_author; }

std::string Book :: getTitle() const{ return m_title; }

std::string Book :: getGenre() const{ return m_genre; }

unsigned int Book :: getYear() const{return m_year; }

unsigned int Book :: getPages() const{return m_pages; }

bool Book :: getIsAvailable() const{return m_isAvailable; }

void Book :: setAvailable(bool status){m_isAvailable = status; }

void Book :: display() const{
    std::cout << "Book details" << std::endl; 
    std::cout << "ID: " << m_id << std::endl; 
    std::cout << "Author: " << m_author << std::endl;
    std::cout << "Title: " << m_title << std::endl; 
    std::cout << "Genre: " << m_genre << std::endl; 
    std::cout << "Year: " << m_year << std::endl; 
    std::cout << "Pages: " << m_pages << std::endl; 
    std::cout << "Available: " << (m_isAvailable ? "YES" : "NO") << std::endl; 

}