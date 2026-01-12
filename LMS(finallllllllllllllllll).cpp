#include <bits/stdc++.h>
using namespace std;

const int MAX_BOOKS = 100;

/* ---------- Utility Function ---------- */
bool isValidBookID(const string& id) {
    if (id.empty()) return false;
    for (char c : id) {
        if (!isdigit(c))
            return false;
    }
    return true;
}

/* ---------- Base Class ---------- */
class Book {
protected:
    string bookID;
    string title;
    string author;
    string genre;
    string review;
    bool isIssued;

public:
    Book() {
        bookID = "";
        title = "";
        author = "";
        genre = "";
        review = "";
        isIssued = false;
    }

    virtual void addBook(string id, string t, string a, string g) {
        bookID = id;
        title = t;
        author = a;
        genre = g;
        isIssued = false;
    }

    virtual void displayBook() {
        cout << "Book ID : " << bookID << endl;
        cout << "Title   : " << title << endl;
        cout << "Author  : " << author << endl;
        cout << "Genre   : " << genre << endl;
        cout << "Status  : " << (isIssued ? "Issued" : "Available") << endl;
        if (!review.empty())
            cout << "Review  : " << review << endl;
        cout << "-----------------------------" << endl;
    }

    string getBookID() {
        return bookID;
    }

    string getGenre() {
        return genre;
    }

    void issueBook() {
        if (!isIssued) {
            isIssued = true;
            cout << "Book Issued Successfully!" << endl;
        } else {
            cout << "Book is Already Issued!" << endl;
        }
    }

    void returnBook() {
        if (isIssued) {
            isIssued = false;
            cout << "Book Returned Successfully!" << endl;
        } else {
            cout << "Book Was Not Issued!" << endl;
        }
    }

    bool matchesID(const string& id) {
        return bookID == id;
    }

    void addReview(string r) {
        review = r;
        cout << "Review Added Successfully!" << endl;
    }
};

/* ---------- Derived Class ---------- */
class Ebook : public Book {
private:
    string fileSize;

public:
    void addBook(string id, string t, string a, string g, string size) {
        Book::addBook(id, t, a, g);
        fileSize = size;
    }

    void displayBook() override {
        Book::displayBook();
        cout << "File Size: " << fileSize << endl;
        cout << "-----------------------------" << endl;
    }
};

/* ---------- Global Data ---------- */
Book* library[MAX_BOOKS];
int bookCount = 0;

/* ---------- Functions ---------- */
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        cout << "Library is Full!" << endl;
        return;
    }

    int choice;
    cout << "Choose Book Type:\n1. Physical Book\n2. Ebook\nEnter: ";
    cin >> choice;
    cin.ignore();

    string id, title, author, genre;

    cout << "Enter Book ID: ";
    getline(cin, id);

    if (!isValidBookID(id)) {
        cout << "❌ Invalid Book ID! Only numeric values are allowed.\n";
        return;
    }

    cout << "Enter Title  : ";
    getline(cin, title);

    cout << "Enter Author : ";
    getline(cin, author);

    cout << "Enter Genre  : ";
    getline(cin, genre);

    if (choice == 1) {
        library[bookCount] = new Book();
        library[bookCount]->addBook(id, title, author, genre);
    } else {
        string fileSize;
        cout << "Enter File Size (e.g. 2MB): ";
        getline(cin, fileSize);

        Ebook* eb = new Ebook();
        eb->addBook(id, title, author, genre, fileSize);
        library[bookCount] = eb;
    }

    bookCount++;
    cout << "✅ Book Added Successfully!" << endl;
}

void showAllBooks() {
    if (bookCount == 0) {
        cout << "No Books in Library." << endl;
        return;
    }

    for (int i = 0; i < bookCount; i++)
        library[i]->displayBook();
}

void searchBook() {
    string id;
    cout << "Enter Book ID to Search: ";
    cin >> id;

    if (!isValidBookID(id)) {
        cout << "❌ Invalid Book ID format!" << endl;
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        if (library[i]->matchesID(id)) {
            library[i]->displayBook();
            return;
        }
    }
    cout << "Book Not Found!" << endl;
}

void issueBook() {
    string id;
    cout << "Enter Book ID to Issue: ";
    cin >> id;

    if (!isValidBookID(id)) {
        cout << "❌ Invalid Book ID format!" << endl;
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        if (library[i]->matchesID(id)) {
            library[i]->issueBook();
            return;
        }
    }
    cout << "Book Not Found!" << endl;
}

void returnBook() {
    string id;
    cout << "Enter Book ID to Return: ";
    cin >> id;

    if (!isValidBookID(id)) {
        cout << "❌ Invalid Book ID format!" << endl;
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        if (library[i]->matchesID(id)) {
            library[i]->returnBook();
            return;
        }
    }
    cout << "Book Not Found!" << endl;
}

void addReviewToBook() {
    string id;
    cout << "Enter Book ID to Add Review: ";
    cin >> id;
    cin.ignore();

    if (!isValidBookID(id)) {
        cout << "❌ Invalid Book ID format!" << endl;
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        if (library[i]->matchesID(id)) {
            string rev;
            cout << "Enter Review: ";
            getline(cin, rev);
            library[i]->addReview(rev);
            return;
        }
    }
    cout << "Book Not Found!" << endl;
}

void showBooksByGenre() {
    cin.ignore();
    string g;
    cout << "Enter Genre: ";
    getline(cin, g);

    bool found = false;
    for (int i = 0; i < bookCount; i++) {
        if (library[i]->getGenre() == g) {
            library[i]->displayBook();
            found = true;
        }
    }

    if (!found)
        cout << "No Books Found in This Genre." << endl;
}

/* ---------- Main ---------- */
int main() {
    int choice;

    do {
        cout << "\n======== Library Menu ========" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Show All Books" << endl;
        cout << "3. Search Book by ID" << endl;
        cout << "4. Issue Book" << endl;
        cout << "5. Return Book" << endl;
        cout << "6. Add Review to Book" << endl;
        cout << "7. Show Books by Genre" << endl;
        cout << "8. Exit" << endl;
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: showAllBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: addReviewToBook(); break;
            case 7: showBooksByGenre(); break;
            case 8: cout << "Exiting Program...\n"; break;
            default: cout << "Invalid Choice!\n";
        }
    } while (choice != 8);

    for (int i = 0; i < bookCount; i++)
        delete library[i];

    return 0;
}
