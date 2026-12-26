#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// This function changes all letters in a string to lowercase
string makeLowerCase(string s)
{
    for (int i = 0; i < s.length(); i++)
    {
        if (s[i] >= 'A' && s[i] <= 'Z')
        {
            s[i] = s[i] + 32;   // 'A' is 65, 'a' is 97, so add 32
        }
    }
    return s;
}


// Book class
class Book
{
private:
    int id;
    string title;
    string author;
    bool issued;

public:
    // default constructor
    Book()
    {
        id = 0;
        title = "";
        author = "";
        issued = false;
    }

    // constructor with values
    Book(int newId, string newTitle, string newAuthor)
    {
        id = newId;
        title = newTitle;
        author = newAuthor;
        issued = false;
    }

    // getter functions
    int getId()       { return id; }
    string getTitle() { return title; }
    string getAuthor(){ return author; }
    bool isIssued()   { return issued; }

    // setter functions
    void setTitle(string t)   { title = t; }
    void setAuthor(string a)  { author = a; }
    void setIssued(bool b)    { issued = b; }

    // print the book info on screen
    void showBook()
    {
        cout << "ID: " << id << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        if (issued == true)
            cout << "Status: Issued" << endl;
        else
            cout << "Status: Available" << endl;
        cout << "----------------------" << endl;
    }
};

// Library class
// This class keeps all the books and does all the work
class Library
{
private:
    vector<Book> books;   // this is our list of books
    string fileName;

public:
    // constructor - just set the file name
    Library()
    {
        fileName = "books.txt";
    }

    // ---------- ADD BOOK ----------
    void addBook()
    {
        int id;
        cout << "Enter book id: ";
        cin >> id;

        // check if id is valid
        if (id <= 0)
        {
            cout << "Error: id must be a positive number" << endl;
            return;
        }

        // check if id already exists
        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getId() == id)
            {
                cout << "Error: this id already exists" << endl;
                return;
            }
        }

        cin.ignore();   // clear the newline before getline

        string title, author;
        cout << "Enter book title: ";
        getline(cin, title);
        cout << "Enter book author: ";
        getline(cin, author);

        // check if user typed nothing
        if (title == "" || author == "")
        {
            cout << "Error: title and author cannot be empty" << endl;
            return;
        }

        // make a new book and add it to list
        Book b(id, title, author);
        books.push_back(b);
        cout << "Book added successfully!" << endl;
    }

    // ---------- VIEW ALL BOOKS ----------
    void viewBooks()
    {
        if (books.size() == 0)
        {
            cout << "No books in the library yet" << endl;
            return;
        }

        cout << endl;
        cout << "===== ALL BOOKS =====" << endl;
        for (int i = 0; i < books.size(); i++)
        {
            books[i].showBook();
        }
    }

    // ---------- SEARCH BOOK ----------
    void searchBook()
    {
        if (books.size() == 0)
        {
            cout << "No books to search" << endl;
            return;
        }

        int choice;
        cout << "Search by: 1) ID  2) Title  3) Author" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        bool found = false;

        if (choice == 1)
        {
            int id;
            cout << "Enter id to search: ";
            cin >> id;

            for (int i = 0; i < books.size(); i++)
            {
                if (books[i].getId() == id)
                {
                    books[i].showBook();
                    found = true;
                }
            }
        }
        else if (choice == 2)
        {
            cin.ignore();
            string searchTitle;
            cout << "Enter title to search: ";
            getline(cin, searchTitle);

            string searchLow = makeLowerCase(searchTitle);

            for (int i = 0; i < books.size(); i++)
            {
                string bookTitleLow = makeLowerCase(books[i].getTitle());
                // find returns npos if not found
                if (bookTitleLow.find(searchLow) != string::npos)
                {
                    books[i].showBook();
                    found = true;
                }
            }
        }
        else if (choice == 3)
        {
            cin.ignore();
            string searchAuthor;
            cout << "Enter author to search: ";
            getline(cin, searchAuthor);

            string searchLow = makeLowerCase(searchAuthor);

            for (int i = 0; i < books.size(); i++)
            {
                string bookAuthorLow = makeLowerCase(books[i].getAuthor());
                if (bookAuthorLow.find(searchLow) != string::npos)
                {
                    books[i].showBook();
                    found = true;
                }
            }
        }
        else
        {
            cout << "Invalid choice" << endl;
            return;
        }

        if (found == false)
        {
            cout << "No book found" << endl;
        }
    }

    // ---------- UPDATE BOOK ----------
    void updateBook()
    {
        int id;
        cout << "Enter id of book to update: ";
        cin >> id;

        // find the book first
        int position = -1;
        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getId() == id)
            {
                position = i;
                break;
            }
        }

        if (position == -1)
        {
            cout << "Book not found" << endl;
            return;
        }

        cin.ignore();

        string newTitle, newAuthor;
        cout << "Enter new title (press enter to keep old): ";
        getline(cin, newTitle);
        cout << "Enter new author (press enter to keep old): ";
        getline(cin, newAuthor);

        // only change if user typed something new
        if (newTitle != "")
        {
            books[position].setTitle(newTitle);
        }
        if (newAuthor != "")
        {
            books[position].setAuthor(newAuthor);
        }

        cout << "Book updated successfully!" << endl;
    }

    // ---------- DELETE BOOK ----------
    void deleteBook()
    {
        int id;
        cout << "Enter id of book to delete: ";
        cin >> id;

        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getId() == id)
            {
                books.erase(books.begin() + i);
                cout << "Book deleted successfully!" << endl;
                return;   // stop here, we are done
            }
        }

        cout << "Book not found" << endl;
    }

    // ---------- ISSUE BOOK ----------
    void issueBook()
    {
        int id;
        cout << "Enter id of book to issue: ";
        cin >> id;

        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getId() == id)
            {
                if (books[i].isIssued() == true)
                {
                    cout << "Sorry, this book is already issued" << endl;
                }
                else
                {
                    books[i].setIssued(true);
                    cout << "Book issued successfully!" << endl;
                }
                return;
            }
        }

        cout << "Book not found" << endl;
    }

    // ---------- RETURN BOOK ----------
    void returnBook()
    {
        int id;
        cout << "Enter id of book to return: ";
        cin >> id;

        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getId() == id)
            {
                if (books[i].isIssued() == false)
                {
                    cout << "This book is not issued so you cant return it" << endl;
                }
                else
                {
                    books[i].setIssued(false);
                    cout << "Book returned successfully!" << endl;
                }
                return;
            }
        }

        cout << "Book not found" << endl;
    }

    // ---------- SAVE TO FILE ----------
    void saveToFile()
    {
        ofstream outFile("library.txt");

        if (!outFile)
        {
            cout << "Error: could not open file to save" << endl;
            return;
        }

        // write one book info in 4 lines
        for (int i = 0; i < books.size(); i++)
        {
            outFile << books[i].getId() << endl;
            outFile << books[i].getTitle() << endl;
            outFile << books[i].getAuthor() << endl;
            outFile << books[i].isIssued() << endl;
        }

        outFile.close();
        cout << "Books saved to file!" << endl;
    }

    // ---------- LOAD FROM FILE ----------
    void loadFromFile()
    {
        ifstream inFile("library.txt");

        // if file does not exist just return
        // because its the first time running the program
        if (!inFile)
        {
            return;
        }

        books.clear();   // clear old data first

        int id, issuedNumber;
        string title, author;

        // read until we cant read more
        while (inFile >> id)
        {
            inFile.ignore();   // skip the newline after id
            getline(inFile, title);
            getline(inFile, author);

            if (!(inFile >> issuedNumber))
            {
                break;   // something wrong with file, stop
            }

            Book b(id, title, author);

            if (issuedNumber == 1)
            {
                b.setIssued(true);
            }

            books.push_back(b);
        }

        inFile.close();
        cout << "Books loaded from file!" << endl;
    }
};

int main()
{
    Library myLibrary;

    // load books from file when program starts
    myLibrary.loadFromFile();

    int choice = -1;

    while (choice != 0)
    {
        cout << endl;
        cout << "===== LIBRARY MANAGEMENT SYSTEM =====" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. View Books" << endl;
        cout << "3. Search Book" << endl;
        cout << "4. Update Book" << endl;
        cout << "5. Delete Book" << endl;
        cout << "6. Issue Book" << endl;
        cout << "7. Return Book" << endl;
        cout << "8. Save Data" << endl;
        cout << "9. Load Data" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";

        cin >> choice;

        // if user typed a letter instead of number
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number!" << endl;
            continue;
        }

        if (choice == 1)
            myLibrary.addBook();
        else if (choice == 2)
            myLibrary.viewBooks();
        else if (choice == 3)
            myLibrary.searchBook();
        else if (choice == 4)
            myLibrary.updateBook();
        else if (choice == 5)
            myLibrary.deleteBook();
        else if (choice == 6)
            myLibrary.issueBook();
        else if (choice == 7)
            myLibrary.returnBook();
        else if (choice == 8)
            myLibrary.saveToFile();
        else if (choice == 9)
            myLibrary.loadFromFile();
        else if (choice == 0)
        {
            // save books before exit so nothing is lost
            myLibrary.saveToFile();
            cout << "Bye!" << endl;
        }
        else
            cout << "Wrong choice, please try again" << endl;
    }

    return 0;
}
