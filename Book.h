#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

class Book {
private:
    std::string id;
    std::string name;
    std::string author;

public:
    // Constructors
    Book() = default;
    Book(const std::string& bookId, const std::string& bookName, const std::string& bookAuthor);

    // Getters
    std::string getId() const;
    std::string getName() const;
    std::string getAuthor() const;

    // Setters
    void setId(const std::string& bookId);
    void setName(const std::string& bookName);
    void setAuthor(const std::string& bookAuthor);

    // Utility
    std::string toString() const;
    static Book fromString(const std::string& line, const std::string& delimiter = "*");
};

#endif // BOOK_H
