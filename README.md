# EduLibrary Management System

A robust, modular command-line application for managing a book library. Built in modern C++ with clean architecture, proper encapsulation, and comprehensive file-based storage.

## Features

✨ **Core Features:**
- ✅ Add new books with ID, name, and author
- ✅ Display all books in a formatted table
- ✅ Search books by ID (exact match)
- ✅ Search books by name (partial match, case-insensitive)
- ✅ Delete books by ID
- ✅ Update book information
- ✅ View total number of books
- ✅ File-based persistence with automatic save

## Architecture

### Modular Design
```
src/
├── main.cpp              # Entry point with menu-driven interface
├── Book.h / Book.cpp     # Book model class with encapsulation
└── LibraryManager.h / LibraryManager.cpp  # Library management logic
```

### Key Improvements
1. **Separation of Concerns**: Each class has a single responsibility
2. **Encapsulation**: Proper getters/setters and private data members
3. **Better Error Handling**: Validation and error messages
4. **Reusability**: Clean API for library operations
5. **Modern C++ Practices**: Smart use of STL, const-correctness, and comments
6. **Code Quality**: Comprehensive documentation and consistent naming

## Tech Stack
- **Language**: C++17
- **Build**: CMake or Make
- **Storage**: Text file (bookData.txt)
- **Platform**: Cross-platform (Linux, Windows, macOS)

## Building the Project

### Using CMake
```bash
mkdir build
cd build
cmake ..
make
```

### Using Make
```bash
make
```

### Using g++ directly
```bash
g++ -std=c++17 -Wall -Wextra -o library_management_system src/main.cpp src/Book.cpp src/LibraryManager.cpp
```

## Running the Application

```bash
# Using make
make run

# Direct execution
./library_management_system
```

## File Format

Books are stored in `bookData.txt` with the following format:
```
ID*BookName*AuthorName
```

Example:
```
001*The Great Gatsby*F. Scott Fitzgerald
002*To Kill a Mockingbird*Harper Lee
003*1984*George Orwell
```

## Usage Example

```
**************************************************
              LIBRARY MANAGEMENT SYSTEM
**************************************************
1. Show All Books
2. Search Book by ID
3. Search Book by Name
4. Add Book (ADMIN)
5. Delete Book (ADMIN)
6. Update Book (ADMIN)
7. View Total Books
8. Exit
**************************************************
Enter Your Choice: 1

================================================================================
	Book ID        Book Name                     Author
--------------------------------------------------------------------------------
	001            The Great Gatsby              F. Scott Fitzgerald
	002            To Kill a Mockingbird         Harper Lee
	003            1984                          George Orwell
================================================================================
Total Books: 3
```

## Class Documentation

### Book Class
Represents a single book with the following operations:
- Constructors: Default and parameterized
- Getters: `getId()`, `getName()`, `getAuthor()`
- Setters: `setId()`, `setName()`, `setAuthor()`
- Utilities: `toString()`, `fromString()`

### LibraryManager Class
Manages library operations:
- `addBook(book)`: Add a new book
- `getAllBooks()`: Get all books
- `searchBookById(id)`: Find book by ID
- `searchBookByName(name)`: Find books by name (partial match)
- `deleteBook(id)`: Remove a book
- `updateBook(id, newBook)`: Modify book information
- `getTotalBooks()`: Get book count
- `displayAllBooks()`: Print formatted table
- `displayBook(book)`: Print single book details

## Future Enhancements

- [ ] SQLite database backend
- [ ] User authentication system
- [ ] Book categories and tags
- [ ] Issue/return tracking
- [ ] Search by author
- [ ] Book availability status
- [ ] Web-based UI
- [ ] REST API

## Contributing

Feel free to fork this project and submit pull requests for any improvements!

## License

Open source - available for educational and commercial use.

## Author

**Ansh23coder** - Educational Project
