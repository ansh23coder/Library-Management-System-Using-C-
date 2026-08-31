#include "Book.h"
#include <sstream>

/**
 * @brief Constructor: Initialize a book with ID, name, and author
 */
Book::Book(const std::string& bookId, const std::string& bookName, const std::string& bookAuthor)
    : id(bookId), name(bookName), author(bookAuthor) {}

/**
 * @brief Get the book ID
 * @return The book's unique identifier
 */
std::string Book::getId() const {
    return id;
}

/**
 * @brief Get the book name
 * @return The title of the book
 */
std::string Book::getName() const {
    return name;
}

/**
 * @brief Get the author name
 * @return The author of the book
 */
std::string Book::getAuthor() const {
    return author;
}

/**
 * @brief Set the book ID
 * @param bookId The new book ID
 */
void Book::setId(const std::string& bookId) {
    if (!bookId.empty()) {
        id = bookId;
    }
}

/**
 * @brief Set the book name
 * @param bookName The new book name
 */
void Book::setName(const std::string& bookName) {
    if (!bookName.empty()) {
        name = bookName;
    }
}

/**
 * @brief Set the author name
 * @param bookAuthor The new author name
 */
void Book::setAuthor(const std::string& bookAuthor) {
    if (!bookAuthor.empty()) {
        author = bookAuthor;
    }
}

/**
 * @brief Convert book to string format (delimiter-separated)
 * @return String representation: "ID*Name*Author"
 */
std::string Book::toString() const {
    return id + "*" + name + "*" + author;
}

/**
 * @brief Create a Book object from a delimited string
 * @param line The input string in format: "ID*Name*Author"
 * @param delimiter The delimiter character (default: "*")
 * @return A Book object with parsed data
 */
Book Book::fromString(const std::string& line, const std::string& delimiter) {
    std::string bookId, bookName, bookAuthor;
    size_t pos = 0;
    size_t found = line.find(delimiter);

    if (found != std::string::npos) {
        bookId = line.substr(pos, found - pos);
        pos = found + delimiter.length();
        found = line.find(delimiter, pos);

        if (found != std::string::npos) {
            bookName = line.substr(pos, found - pos);
            pos = found + delimiter.length();
            bookAuthor = line.substr(pos);
        } else {
            bookName = line.substr(pos);
        }
    } else {
        bookId = line;
    }

    return Book(bookId, bookName, bookAuthor);
}
