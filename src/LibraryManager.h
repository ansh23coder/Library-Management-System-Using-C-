#ifndef LIBRARYMANAGER_H
#define LIBRARYMANAGER_H

#include "Book.h"
#include <vector>
#include <string>
#include <memory>

/**
 * @class LibraryManager
 * @brief Manages library operations including adding, searching, and displaying books
 * 
 * This class handles all file I/O operations and provides a clean interface
 * for library management operations.
 */
class LibraryManager {
private:
    std::vector<Book> books;
    std::string dataFilePath;

    // Private helper methods
    bool fileExists(const std::string& filename) const;
    bool loadBooksFromFile();
    bool saveBooksToFile() const;

public:
    /**
     * @brief Constructor: Initialize library manager with data file path
     * @param filePath Path to the data file (default: "bookData.txt")
     */
    LibraryManager(const std::string& filePath = "bookData.txt");

    /**
     * @brief Add a new book to the library
     * @param book The book to add
     * @return true if book was added successfully, false otherwise
     */
    bool addBook(const Book& book);

    /**
     * @brief Retrieve all books
     * @return Vector of all books in the library
     */
    const std::vector<Book>& getAllBooks() const;

    /**
     * @brief Search for a book by ID
     * @param id The book ID to search for
     * @return Pointer to the Book if found, nullptr otherwise
     */
    Book* searchBookById(const std::string& id);
    const Book* searchBookById(const std::string& id) const;

    /**
     * @brief Search for books by name (partial match)
     * @param name The book name to search for
     * @return Vector of matching books
     */
    std::vector<Book> searchBookByName(const std::string& name) const;

    /**
     * @brief Delete a book by ID
     * @param id The book ID to delete
     * @return true if book was deleted, false if not found
     */
    bool deleteBook(const std::string& id);

    /**
     * @brief Update a book's information
     * @param id The book ID to update
     * @param newBook The new book information
     * @return true if book was updated, false if not found
     */
    bool updateBook(const std::string& id, const Book& newBook);

    /**
     * @brief Get total number of books
     * @return Number of books in the library
     */
    size_t getTotalBooks() const;

    /**
     * @brief Clear all books from the library
     */
    void clearAllBooks();

    /**
     * @brief Display all books in a formatted table
     */
    void displayAllBooks() const;

    /**
     * @brief Display a single book
     * @param book The book to display
     */
    void displayBook(const Book& book) const;
};

#endif // LIBRARYMANAGER_H
