# Library Management System: Project Report

## 1. Introduction

This project is a console-based Library Management System written in C++. It stores book records, tracks whether each book is issued or available, and saves the data to a text file so it can be loaded the next time the program runs.

## 2. Objectives

- Add, view, search, update and delete book records.
- Issue and return books.
- Keep data between runs using file handling.
- Practise object-oriented programming in C++.

## 3. Tools and Concepts

| Item | Use in this project |
|---|---|
| C++ | Programming language |
| Classes and objects | `Book` and `Library` |
| `vector<Book>` | Dynamic list of books |
| `ifstream`, `ofstream` | Loading and saving `books.txt` |
| Loops and conditions | Menu, searching and validation |

## 4. Program Design

### 4.1 Book class

Holds one book. Its data members are private and are accessed through getters and setters.

| Member | Type | Meaning |
|---|---|---|
| `id` | `int` | Unique book number |
| `title` | `string` | Book title |
| `author` | `string` | Author name |
| `issued` | `bool` | True if the book is issued |

`showBook()` prints these details on screen.

### 4.2 Library class

Holds all books in a vector and performs every operation on them.

| Function | Purpose |
|---|---|
| `addBook()` | Adds a book after checking the ID, title and author |
| `viewBooks()` | Lists all books |
| `searchBook()` | Searches by ID, title or author |
| `updateBook()` | Changes title or author; a blank entry keeps the old value |
| `deleteBook()` | Removes a book by ID |
| `issueBook()` | Marks an available book as issued |
| `returnBook()` | Marks an issued book as available |
| `saveToFile()` | Writes all books to `books.txt` |
| `loadFromFile()` | Reads books from `books.txt` |

The helper `makeLowerCase()` makes title and author searches case-insensitive.

## 5. Program Flow

1. The program loads `books.txt`, if it exists.
2. It shows a menu with options 0 to 9.
3. It runs the chosen operation and shows the menu again.
4. On option 0, it saves the books and exits.

## 6. File Format

Each book takes four lines: ID, title, author and issued status (1 or 0).

```
101
Programming in C++
A. Author
0
```

## 7. Validation and Error Handling

- IDs must be positive and unique when a book is added.
- Title and author cannot be empty.
- A book cannot be issued twice, or returned if it was not issued.
- A non-numeric menu choice is rejected.
- A missing data file on the first run is handled silently.

## 8. Limitations

| Problem | Effect |
|---|---|
| End of input (Ctrl+D, or Ctrl+Z then Enter on Windows) at the menu | `cin.fail()` stays true after each retry, so the menu loops forever |
| An ID such as `12abc` when adding | ID becomes 12 and the leftover text spills into the title (`bc`) |
| Load Data (option 9) with unsaved changes | Unsaved changes are lost |
| Damaged data file | Loading can stop early, and saving later overwrites the remaining records |
| Deleting an issued book | Allowed without any warning |
| Blank search text | Matches every book |

## 9. Suggested Improvements

Stop cleanly at end of input by adding this inside the `if (cin.fail())` block, before `cin.clear()`:

```cpp
if (cin.eof()) break;
```

Discard the rest of the line after reading a number, in place of `cin.ignore()` (requires `#include <limits>`):

```cpp
cin.ignore(numeric_limits<streamsize>::max(), '\n');
```

This stops leftover text reaching the title, although `12abc` is still read as 12.

Other possible additions are borrower names, due dates, fines, and a warning before deleting or reloading.

## 10. Conclusion

The system covers the main tasks of a small library and demonstrates classes, encapsulation, vectors, string searching and file handling. Stronger input handling and safer file operations are the most useful next steps.
