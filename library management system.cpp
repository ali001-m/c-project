#include <iostream>
#include <string>
#include <fstream>

using namespace std;

// Maximum number of books in the library
const int MAX_BOOKS = 100;

// Base class Book
class Book {
protected:
    int bookID;
    string title;
    string author;
    bool isBorrowed;

public:
    Book() : bookID(0), title(""), author(""), isBorrowed(false) {}
    
    virtual void setBookDetails(int id, string t, string a) {
        bookID = id;
        title = t;
        author = a;
        isBorrowed = false;
    }

    virtual int getBookID() const { return bookID; }
    virtual string getTitle() const { return title; }
    virtual string getAuthor() const { return author; }
    virtual bool getIsBorrowed() const { return isBorrowed; }

    virtual void borrowBook() { isBorrowed = true; }
    virtual void returnBook() { isBorrowed = false; }

    virtual void displayBookDetails() const {
        cout << "Book ID: " << bookID << "\nTitle: " << title << "\nAuthor: " << author << "\nStatus: "
             << (isBorrowed ? "Borrowed" : "Available") << endl;
    }

    virtual void writeToFile(fstream &fs) const {
        fs << bookID << '\n' << title << '\n' << author << '\n' << isBorrowed << '\n';
    }

    virtual void readFromFile(fstream &fs) {
        fs >> bookID;
        fs.ignore(); // Ignore the newline character
        getline(fs, title);
        getline(fs, author);
        fs >> isBorrowed;
    }
};

// Derived class EBook
class EBook : public Book {
private:
    string fileFormat;

public:
    EBook() : Book(), fileFormat("") {}

    void setBookDetails(int id, string t, string a, string format) {
        Book::setBookDetails(id, t, a);
        fileFormat = format;
    }

    string getFileFormat() const { return fileFormat; }

    void displayBookDetails() const  {
        Book::displayBookDetails();
        cout << "File Format: " << fileFormat << endl;
    }

    void writeToFile(fstream &fs) const  {
        fs << "EBOOK" << '\n';
        Book::writeToFile(fs);
        fs << fileFormat << '\n';
    }

    void readFromFile(fstream &fs) {
        Book::readFromFile(fs);
        fs.ignore(); // Ignore the newline character
        getline(fs, fileFormat);
    }
};

// Library class
class Library {
private:
    Book* books[MAX_BOOKS];
    int bookCount;

public:
    Library() : bookCount(0) {
        loadLibraryFromFile();
    }

    ~Library() {
        saveLibraryToFile();
        for (int i = 0; i < bookCount; i++) {
            delete books[i];
        }
    }

    void addBook(Book* book) {
        if (bookCount < MAX_BOOKS) {
            books[bookCount] = book;
            bookCount++;
        } else {
            cout << "Library is full. Cannot add more books." << endl;
        }
    }

    void displayBooks() const {
        for (int i = 0; i < bookCount; i++) {
            books[i]->displayBookDetails();
            cout << "---------------------------" << endl;
        }
    }

    void borrowBook(int bookID) {
        for (int i = 0; i < bookCount; i++) {
            if (books[i]->getBookID() == bookID) {
                if (!books[i]->getIsBorrowed()) {
                    books[i]->borrowBook();
                    cout << "Book borrowed successfully." << endl;
                } else {
                    cout << "Book is already borrowed." << endl;
                }
                return;
            }
        }
        cout << "Book not found." << endl;
    }

    void returnBook(int bookID) {
        for (int i = 0; i < bookCount; i++) {
            if (books[i]->getBookID() == bookID) {
                if (books[i]->getIsBorrowed()) {
                    books[i]->returnBook();
                    cout << "Book returned successfully." << endl;
                } else {
                    cout << "Book was not borrowed." << endl;
                }
                return;
            }
        }
        cout << "Book not found." << endl;
    }

    void saveLibraryToFile() const {
        fstream fs("library.txt", ios::out);
        fs << bookCount << '\n';
        for (int i = 0; i < bookCount; i++) {
            const EBook* ebook = dynamic_cast<const EBook*>(books[i]);
            if (ebook) {
                ebook->writeToFile(fs);
            } else {
                fs << "BOOK" << '\n';
                books[i]->writeToFile(fs);
            }
        }
    }

    void loadLibraryFromFile() {
        fstream fs("library.txt", ios::in);
        if (!fs.is_open()) return;

        fs >> bookCount;
        fs.ignore(); // Ignore the newline character
        for (int i = 0; i < bookCount; i++) {
            string type;
            getline(fs, type);
            if (type == "BOOK") {
                books[i] = new Book();
                books[i]->readFromFile(fs);
            } else if (type == "EBOOK") {
                books[i] = new EBook();
                books[i]->readFromFile(fs);
            }
        }
    }
};

int main() {
    Library library;

    // Adding books to the library (initial data)
    Book* book1 = new Book();
    book1->setBookDetails(1, "The Great Gatsby", "F. Scott Fitzgerald");
    library.addBook(book1);

    Book* book2 = new Book();
    book2->setBookDetails(2, "1984", "George Orwell");
    library.addBook(book2);
    
     Book* book3 = new Book();
    book3->setBookDetails(3, "A Tale of Two Cities", "Charles Dickens");
    library.addBook(book3);
    
    Book* book4 = new Book();
    book4->setBookDetails(4, "The Little Prince", "Antoine de Saint-Exupery");
    library.addBook(book4);
    
    Book* book5 = new Book();
    book5->setBookDetails(5, "The Alchemist", "Paulo Coelho");
    library.addBook(book5);

    Book* book6 = new Book();
    book6->setBookDetails(6, "Harry Potter and the Philosopher's Stone", "J.K. Rowling");
    library.addBook(book6);

    Book* book7 = new Book();
    book7->setBookDetails(7, "Lockdown", "Alexander Gordon Smith");
    library.addBook(book7);
 
    Book* book8 = new Book();
    book8->setBookDetails(8, "Pride and Prejudice", "Jane Austen");
    library.addBook(book8);
 
    Book* book9 = new Book();
    book9->setBookDetails(9, "Great Expectations", "Charles Dickens");
    library.addBook(book9);
 
    EBook* ebook1 = new EBook();
    ebook1->setBookDetails(10, "To Kill a Mockingbird", "Harper Lee", "PDF");
    library.addBook(ebook1);
    

    int choice;
    do {
        cout << "\t\t-------------------------\n";
        cout << "\t\tLibrary Management System\n";
        cout << "\t\t-------------------------\n";
        cout << "1. Display Books\n";
        cout << "2. Borrow Book\n";
        cout << "3. Return Book\n";
        cout << "4. Add Book\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number between 1 and 5.\n";
            cin.clear();           // clear error flag
            cin.ignore(10000, '\n'); // discard invalid input
            continue;
        }

        int bookID;
        string title, author, format;

        switch (choice) {
            case 1:
                library.displayBooks();
                break;
            case 2:
                cout << "Enter Book ID to borrow: ";
                cin >> bookID;
                library.borrowBook(bookID);
                break;
            case 3:
                cout << "Enter Book ID to return: ";
                cin >> bookID;
                library.returnBook(bookID);
                break;
            case 4:
                int bookType;
                cout << "Enter Book Type (1 for Book, 2 for EBook): ";
                cin >> bookType;
                cout << "Enter Book ID: ";
                cin >> bookID;
                cin.ignore();  // Ignore newline character left in the buffer
                cout << "Enter Book Title: ";
                getline(cin, title);
                cout << "Enter Book Author: ";
                getline(cin, author);
                if (bookType == 1) {
                    Book* newBook = new Book();
                    newBook->setBookDetails(bookID, title, author);
                    library.addBook(newBook);
                } else if (bookType == 2) {
                    cout << "Enter File Format: ";
                    getline(cin, format);
                    EBook* newEBook = new EBook();
                    newEBook->setBookDetails(bookID, title, author, format);
                    library.addBook(newEBook);
                } else {
                    cout << "Invalid book type." << endl;
                }
                break;
            case 5:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);

    return 0;
}

