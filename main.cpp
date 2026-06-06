#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

struct Book {
    int id;
    string title;
    string author;
    double price;
};

struct Sale {
    int bookId;
    int quantity;
    double totalPrice;
};

vector<Book> books;
vector<Sale> sales;

void displayMainPage();
bool login();
void displayBookMenu();
void viewBooks();
void addBook();
void updateBook();
void deleteBook();
void manageSales();
void saveBooksToFile();
void loadBooksFromFile();
void saveSalesToFile();
void loadSalesFromFile();
void pauseScreen();
void clearInput();

int main() {
    displayMainPage();

    while (!login()) {
        cout << "Invalid username or password. Please try again.\n\n";
    }

    loadBooksFromFile();
    loadSalesFromFile();

    int choice;
    do {
        displayMainPage();
        displayBookMenu();
        cout << "Enter your choice: ";

        while (!(cin >> choice)) {
            cout << "Invalid input. Enter a number: ";
            clearInput();
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                viewBooks();
                break;
            case 2:
                addBook();
                saveBooksToFile();
                break;
            case 3:
                updateBook();
                saveBooksToFile();
                break;
            case 4:
                deleteBook();
                saveBooksToFile();
                break;
            case 5:
                cout << "\n------------ GENIUS BOOK SHOP ------------\n";
                cout << "\nCompany Details\n";
                cout << "Company Name: Genius Books\n";
                cout << "Address: No.125, Temple Road, Nugegoda, Colombo 05\n";
                cout << "Contact: geniusbookshop@gmail.com | 0812223334\n";
                pauseScreen();
                break;
            case 6:
                manageSales();
                saveSalesToFile();
                break;
            case 7:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
                pauseScreen();
        }
    } while (choice != 7);

    cout << "Thank you for visiting Genius Books!\n";
    return 0;
}

void displayMainPage() {
    cout << "\n------------ Welcome to GENIUS BOOK SHOP Official Website ------------\n";
}

bool login() {
    string username, password;

    cout << "\n--- Login ---\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return username == "admin" && password == "admin123";
}

void displayBookMenu() {
    cout << "\n--- Genius Books Management Menu ---\n";
    cout << "1. View Available Books\n";
    cout << "2. Add Book\n";
    cout << "3. Update Book\n";
    cout << "4. Delete Book\n";
    cout << "5. View Company Details\n";
    cout << "6. Manage Sales\n";
    cout << "7. Logout\n";
}

void viewBooks() {
    cout << "\n------------ GENIUS BOOK SHOP ------------\n";
    cout << "\nAvailable Books\n\n";

    if (books.empty()) {
        cout << "No books available!\n";
    } else {
        for (const Book& book : books) {
            cout << "ID: " << book.id
                 << " | Title: " << book.title
                 << " | Author: " << book.author
                 << " | Price: LKR " << book.price << "\n";
        }
    }

    pauseScreen();
}

void addBook() {
    Book newBook;

    cout << "\n--- Add New Book ---\n";
    cout << "Enter book ID (or 0 to cancel): ";
    while (!(cin >> newBook.id)) {
        cout << "Invalid input. Enter a numeric ID: ";
        clearInput();
    }

    if (newBook.id == 0) {
        cout << "Add book operation cancelled.\n";
        clearInput();
        pauseScreen();
        return;
    }

    for (const Book& book : books) {
        if (book.id == newBook.id) {
            cout << "Book ID already exists! Try again.\n";
            clearInput();
            pauseScreen();
            return;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter book title: ";
    getline(cin, newBook.title);
    cout << "Enter book author: ";
    getline(cin, newBook.author);
    cout << "Enter book price: ";

    while (!(cin >> newBook.price) || newBook.price < 0) {
        cout << "Invalid price. Enter again: ";
        clearInput();
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    books.push_back(newBook);
    cout << "Book added successfully!\n";
    pauseScreen();
}

void updateBook() {
    int id;
    cout << "\nEnter ID of the book to update (or 0 to cancel): ";

    while (!(cin >> id)) {
        cout << "Invalid input. Enter a numeric ID: ";
        clearInput();
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (id == 0) {
        cout << "Update operation cancelled.\n";
        pauseScreen();
        return;
    }

    for (Book& book : books) {
        if (book.id == id) {
            cout << "Enter new title: ";
            getline(cin, book.title);
            cout << "Enter new author: ";
            getline(cin, book.author);
            cout << "Enter new price: ";

            while (!(cin >> book.price) || book.price < 0) {
                cout << "Invalid price. Try again: ";
                clearInput();
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Book updated successfully!\n";
            pauseScreen();
            return;
        }
    }

    cout << "Book ID not found!\n";
    pauseScreen();
}

void deleteBook() {
    int id;
    cout << "\nEnter ID of the book to delete (or 0 to cancel): ";

    while (!(cin >> id)) {
        cout << "Invalid input. Enter a numeric ID: ";
        clearInput();
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (id == 0) {
        cout << "Delete operation cancelled.\n";
        pauseScreen();
        return;
    }

    for (size_t i = 0; i < books.size(); i++) {
        if (books[i].id == id) {
            books.erase(books.begin() + i);
            cout << "Book deleted successfully!\n";
            pauseScreen();
            return;
        }
    }

    cout << "Book not found.\n";
    pauseScreen();
}

void manageSales() {
    cout << "\n--- Record a Sale ---\n";
    int bookId, quantity;
    double unitPrice = 0.0;

    cout << "Enter Book ID to sell: ";
    while (!(cin >> bookId)) {
        cout << "Invalid input. Enter a numeric ID: ";
        clearInput();
    }

    bool found = false;
    for (const Book& book : books) {
        if (book.id == bookId) {
            found = true;
            unitPrice = book.price;
            break;
        }
    }

    if (!found) {
        cout << "Book ID not found.\n";
        clearInput();
        pauseScreen();
        return;
    }

    cout << "Enter quantity sold: ";
    while (!(cin >> quantity) || quantity <= 0) {
        cout << "Invalid quantity. Try again: ";
        clearInput();
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Sale newSale;
    newSale.bookId = bookId;
    newSale.quantity = quantity;
    newSale.totalPrice = unitPrice * quantity;
    sales.push_back(newSale);

    cout << "Sale recorded successfully! Total: LKR " << newSale.totalPrice << "\n";
    pauseScreen();
}

void saveBooksToFile() {
    ofstream file("books.txt");

    if (!file) {
        cout << "Error opening file for saving!\n";
        return;
    }

    for (const Book& book : books) {
        file << book.id << '\n'
             << book.title << '\n'
             << book.author << '\n'
             << book.price << '\n';
    }
}

void loadBooksFromFile() {
    books.clear();
    ifstream file("books.txt");

    if (!file) return;

    Book book;
    while (file >> book.id) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, book.title);
        getline(file, book.author);
        file >> book.price;
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        books.push_back(book);
    }
}

void saveSalesToFile() {
    ofstream file("sales.txt");

    if (!file) {
        cout << "Error saving sales data!\n";
        return;
    }

    for (const Sale& sale : sales) {
        file << sale.bookId << '\n'
             << sale.quantity << '\n'
             << sale.totalPrice << '\n';
    }
}

void loadSalesFromFile() {
    sales.clear();
    ifstream file("sales.txt");

    if (!file) return;

    Sale sale;
    while (file >> sale.bookId >> sale.quantity >> sale.totalPrice) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        sales.push_back(sale);
    }
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
