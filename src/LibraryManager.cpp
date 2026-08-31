#include "LibraryManager.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <filesystem>

namespace fs = std::filesystem;

/**
 * @brief Constructor: Initialize library manager
 * @param filePath Path to the data file
 */
LibraryManager::LibraryManager(const std::string& filePath)
    : dataFilePath(filePath) {
    loadBooksFromFile();
}

/**
 * @brief Check if a file exists
 * @param filename The filename to check
 * @return true if file exists, false otherwise
 */
bool LibraryManager::fileExists(const std::string& filename) const {
    std::ifstream file(filename);
    return file.good();
}

/**
 * @brief Load books from file into memory
 * @return true if successful, false otherwise
 */
bool LibraryManager::loadBooksFromFile() {
    if (!fileExists(dataFilePath)) {
        std::cerr << "Data file not found. Starting with empty library." << std::endl;
        return false;
    }

    std::ifstream file(dataFilePath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for reading!" << std::endl;
        return false;
    }

    books.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            books.push_back(Book::fromString(line));
        }
    }

    file.close();
    return true;
}

/**
 * @brief Save books from memory to file
 * @return true if successful, false otherwise
 */
bool LibraryManager::saveBooksToFile() const {
    std::ofstream file(dataFilePath, std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for writing!" << std::endl;
        return false;
    }

    for (const auto& book : books) {
        file << book.toString() << std::endl;
    }

    file.close();
    return true;
}

/**
 * @brief Add a new book to the library
 * @param book The book to add
 * @return true if added successfully, false otherwise
 */
bool LibraryManager::addBook(const Book& book) {
    if (book.getId().empty() || book.getName().empty() || book.getAuthor().empty()) {
        std::cerr << "Error: All book fields must be non-empty!" << std::endl;
        return false;
    }

    // Check for duplicate ID
    if (searchBookById(book.getId()) != nullptr) {
        std::cerr << "Error: Book with ID '" << book.getId() << "' already exists!" << std::endl;
        return false;
    }

    books.push_back(book);
    return saveBooksToFile();
}

/**
 * @brief Retrieve all books
 * @return Const reference to the books vector
 */
const std::vector<Book>& LibraryManager::getAllBooks() const {
    return books;
}

/**
 * @brief Search for a book by ID (non-const version)
 * @param id The book ID
 * @return Pointer to the book, or nullptr if not found
 */
Book* LibraryManager::searchBookById(const std::string& id) {
    auto it = std::find_if(books.begin(), books.end(),
        [&id](const Book& book) { return book.getId() == id; });
    
    return (it != books.end()) ? &(*it) : nullptr;
}

/**
 * @brief Search for a book by ID (const version)
 * @param id The book ID
 * @return Const pointer to the book, or nullptr if not found
 */
const Book* LibraryManager::searchBookById(const std::string& id) const {
    auto it = std::find_if(books.begin(), books.end(),
        [&id](const Book& book) { return book.getId() == id; });
    
    return (it != books.end()) ? &(*it) : nullptr;
}

/**
 * @brief Search for books by name (partial match, case-insensitive)
 * @param name The search term
 * @return Vector of matching books
 */
std::vector<Book> LibraryManager::searchBookByName(const std::string& name) const {
    std::vector<Book> results;
    std::string lowerName = name;
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

    for (const auto& book : books) {
        std::string bookName = book.getName();
        std::transform(bookName.begin(), bookName.end(), bookName.begin(), ::tolower);
        
        if (bookName.find(lowerName) != std::string::npos) {
            results.push_back(book);
        }
    }

    return results;
}

/**
 * @brief Delete a book by ID
 * @param id The book ID
 * @return true if deleted, false if not found
 */
bool LibraryManager::deleteBook(const std::string& id) {
    auto it = std::find_if(books.begin(), books.end(),
        [&id](const Book& book) { return book.getId() == id; });
    
    if (it == books.end()) {
        std::cerr << "Error: Book with ID '" << id << "' not found!" << std::endl;
        return false;
    }

    books.erase(it);
    return saveBooksToFile();
}

/**
 * @brief Update a book's information
 * @param id The book ID to update
 * @param newBook The new book data
 * @return true if updated, false if not found
 */
bool LibraryManager::updateBook(const std::string& id, const Book& newBook) {
    auto book = searchBookById(id);
    if (book == nullptr) {
        std::cerr << "Error: Book with ID '" << id << "' not found!" << std::endl;
        return false;
    }

    book->setName(newBook.getName());
    book->setAuthor(newBook.getAuthor());
    return saveBooksToFile();
}

/**
 * @brief Get total number of books
 * @return Number of books
 */
size_t LibraryManager::getTotalBooks() const {
    return books.size();
}

/**
 * @brief Clear all books
 */
void LibraryManager::clearAllBooks() {
    books.clear();
    saveBooksToFile();
}

/**
 * @brief Display all books in formatted table
 */
void LibraryManager::displayAllBooks() const {
    if (books.empty()) {
        std::cout << "\n*** No books found in the database! ***\n" << std::endl;
        return;
    }

    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "\t" << std::left << std::setw(15) << "Book ID"
              << std::setw(30) << "Book Name"
              << std::setw(25) << "Author" << std::endl;
    std::cout << std::string(80, '-') << std::endl;

    for (const auto& book : books) {
        std::cout << "\t" << std::left << std::setw(15) << book.getId()
                  << std::setw(30) << book.getName()
                  << std::setw(25) << book.getAuthor() << std::endl;
    }

    std::cout << std::string(80, '=') << std::endl;
    std::cout << "Total Books: " << books.size() << std::endl << std::endl;
}

/**
 * @brief Display a single book
 * @param book The book to display
 */
void LibraryManager::displayBook(const Book& book) const {
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "Book Found!" << std::endl;
    std::cout << std::string(50, '-') << std::endl;
    std::cout << "Book ID: " << book.getId() << std::endl;
    std::cout << "Book Name: " << book.getName() << std::endl;
    std::cout << "Author: " << book.getAuthor() << std::endl;
    std::cout << std::string(50, '=') << std::endl << std::endl;
}
