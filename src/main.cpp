#include <iostream>
#include <string>
#include <cctype>
#include "LibraryManager.h"

using namespace std;

/**
 * @brief Display the main menu
 */
void displayMenu() {
    cout << "\n" << string(50, '*') << endl;
    cout << "\t  LIBRARY MANAGEMENT SYSTEM" << endl;
    cout << string(50, '*') << endl;
    cout << "1. Show All Books" << endl;
    cout << "2. Search Book by ID" << endl;
    cout << "3. Search Book by Name" << endl;
    cout << "4. Add Book (ADMIN)" << endl;
    cout << "5. Delete Book (ADMIN)" << endl;
    cout << "6. Update Book (ADMIN)" << endl;
    cout << "7. View Total Books" << endl;
    cout << "8. Exit" << endl;
    cout << string(50, '*') << endl;
    cout << "Enter Your Choice: ";
}

/**
 * @brief Get a non-empty string input from user
 * @param prompt The prompt to display
 * @return The user input
 */
string getInputString(const string& prompt) {
    string input;
    do {
        cout << prompt;
        getline(cin, input);
        
        if (input.empty()) {
            cout << "Error: Input cannot be empty!" << endl;
        }
    } while (input.empty());
    
    return input;
}

/**
 * @brief Get a single character choice from user
 * @return The character entered
 */
char getChoice() {
    string input;
    getline(cin, input);
    return (!input.empty()) ? input[0] : '0';
}

/**
 * @brief Handle "Show All Books" operation
 */
void handleShowAllBooks(LibraryManager& manager) {
    manager.displayAllBooks();
}

/**
 * @brief Handle "Search by ID" operation
 */
void handleSearchById(LibraryManager& manager) {
    string id = getInputString("Enter Book ID to search: ");
    const Book* book = manager.searchBookById(id);
    
    if (book != nullptr) {
        manager.displayBook(*book);
    } else {
        cout << "\n*** Book with ID \"" << id << "\" not found! ***\n" << endl;
    }
}

/**
 * @brief Handle "Search by Name" operation
 */
void handleSearchByName(LibraryManager& manager) {
    string name = getInputString("Enter Book Name to search: ");
    auto results = manager.searchBookByName(name);
    
    if (results.empty()) {
        cout << "\n*** No books found with name \"" << name << "\" ***\n" << endl;
    } else {
        cout << "\n" << string(80, '=') << endl;
        cout << "Search Results for \"" << name << "\":" << endl;
        cout << string(80, '-') << endl;
        
        for (const auto& book : results) {
            cout << "\tBook ID: " << book.getId() << endl;
            cout << "\tBook Name: " << book.getName() << endl;
            cout << "\tAuthor: " << book.getAuthor() << endl;
            cout << string(80, '-') << endl;
        }
        cout << endl;
    }
}

/**
 * @brief Handle "Add Book" operation
 */
void handleAddBook(LibraryManager& manager) {
    cout << "\n--- Add New Book ---" << endl;
    
    string id = getInputString("Enter Book ID: ");
    string name = getInputString("Enter Book Name: ");
    string author = getInputString("Enter Author's Name: ");
    
    Book newBook(id, name, author);
    
    if (manager.addBook(newBook)) {
        cout << "\n*** Book added successfully! ***\n" << endl;
    } else {
        cout << "\n*** Failed to add book! ***\n" << endl;
    }
}

/**
 * @brief Handle "Delete Book" operation
 */
void handleDeleteBook(LibraryManager& manager) {
    string id = getInputString("Enter Book ID to delete: ");
    
    if (manager.deleteBook(id)) {
        cout << "\n*** Book deleted successfully! ***\n" << endl;
    } else {
        cout << "\n*** Failed to delete book! ***\n" << endl;
    }
}

/**
 * @brief Handle "Update Book" operation
 */
void handleUpdateBook(LibraryManager& manager) {
    string id = getInputString("Enter Book ID to update: ");
    
    const Book* existingBook = manager.searchBookById(id);
    if (existingBook == nullptr) {
        cout << "\n*** Book with ID \"" << id << "\" not found! ***\n" << endl;
        return;
    }
    
    cout << "\n--- Current Book Information ---" << endl;
    manager.displayBook(*existingBook);
    
    string newName = getInputString("Enter new Book Name: ");
    string newAuthor = getInputString("Enter new Author Name: ");
    
    Book updatedBook(id, newName, newAuthor);
    
    if (manager.updateBook(id, updatedBook)) {
        cout << "\n*** Book updated successfully! ***\n" << endl;
    } else {
        cout << "\n*** Failed to update book! ***\n" << endl;
    }
}

/**
 * @brief Handle "View Total Books" operation
 */
void handleViewTotalBooks(LibraryManager& manager) {
    cout << "\n" << string(40, '=') << endl;
    cout << "Total Books in Library: " << manager.getTotalBooks() << endl;
    cout << string(40, '=') << "\n" << endl;
}

/**
 * @brief Main program loop
 */
int main() {
    LibraryManager manager("bookData.txt");
    char choice;
    bool running = true;

    while (running) {
        displayMenu();
        choice = getChoice();

        switch (choice) {
            case '1':
                handleShowAllBooks(manager);
                break;
            case '2':
                handleSearchById(manager);
                break;
            case '3':
                handleSearchByName(manager);
                break;
            case '4':
                handleAddBook(manager);
                break;
            case '5':
                handleDeleteBook(manager);
                break;
            case '6':
                handleUpdateBook(manager);
                break;
            case '7':
                handleViewTotalBooks(manager);
                break;
            case '8':
                cout << "\nThank you for using Library Management System!" << endl;
                cout << "Goodbye!\n" << endl;
                running = false;
                break;
            default:
                cout << "\n*** Invalid Choice! Please try again. ***\n" << endl;
        }
    }

    return 0;
}
