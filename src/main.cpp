// Library Management System
// An Object-Oriented Programming (OOP) project in C++.
//
// Concepts demonstrated:
//   * classes and objects, encapsulation (private data + public methods)
//   * constructors, including a delegating constructor in Book
//   * inheritance (Member and Librarian extend Person)
//   * abstraction (Person is an abstract class)
//   * polymorphism (virtual role() and display() functions)
//   * composition (Library contains Book and Member objects)
//   * file handling for persistent data

#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#include "Library.h"

using namespace std;

string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

string toLower(string text) {
    transform(text.begin(), text.end(), text.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return text;
}

string readText(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        value = trim(value);
        if (value.empty()) {
            cout << "  Input cannot be empty. Please try again.\n";
        } else if (value.find('|') != string::npos ||
                   value.find(';') != string::npos) {
            cout << "  The characters '|' and ';' are not allowed.\n";
        } else {
            return value;
        }
    }
}

int readInt(const string& prompt, int minimum, int maximum) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minimum && value <= maximum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "  Please enter a number between " << minimum << " and "
             << maximum << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

bool confirm(const string& prompt) {
    string answer = toLower(readText(prompt));
    return answer == "yes" || answer == "y";
}

void addBook(Library& library) {
    cout << '\n';
    string isbn = readText("Enter ISBN: ");
    string title = readText("Enter book title: ");
    string author = readText("Enter author: ");
    string category = readText("Enter category: ");
    int copies = readInt("Enter number of copies: ", 1, 1000);
    cout << '\n'
         << library.addBook(Book(isbn, title, author, category, copies))
         << '\n';
}

void addMember(Library& library) {
    cout << '\n';
    int id = readInt("Enter member ID: ", 1, 999999);
    string name = readText("Enter member name: ");
    string email = readText("Enter email: ");
    cout << "1. Student (can borrow 3 books)\n"
         << "2. Faculty (can borrow 5 books)\n";
    int type = readInt("Enter membership type: ", 1, 2);
    string membershipType = (type == 2) ? "Faculty" : "Student";
    cout << '\n'
         << library.addMember(Member(id, name, email, membershipType))
         << '\n';
}

void showStaff() {
    // Polymorphism: one container of base-class pointers, but each
    // object answers role() and display() in its own way.
    vector<unique_ptr<Person>> staff;
    staff.push_back(make_unique<Librarian>(
        9001, "Sara Malik", "sara.malik@example.com", "Morning"));
    staff.push_back(make_unique<Librarian>(
        9002, "Hamza Iqbal", "hamza.iqbal@example.com", "Evening"));

    cout << "\nLibrary staff:\n";
    for (const auto& person : staff) {
        person->display();
        cout << '\n';
    }
}

void printMenu() {
    cout << "\n==========================================\n"
         << "      LIBRARY MANAGEMENT SYSTEM\n"
         << "==========================================\n"
         << "1.  Add a book\n"
         << "2.  Display all books\n"
         << "3.  Search books\n"
         << "4.  Add a member\n"
         << "5.  Display all members\n"
         << "6.  Issue a book\n"
         << "7.  Return a book\n"
         << "8.  View a member's borrowed books\n"
         << "9.  Remove a book\n"
         << "10. Remove a member\n"
         << "11. Library statistics\n"
         << "12. Library staff\n"
         << "13. Load sample data\n"
         << "0.  Exit\n"
         << "------------------------------------------\n";
}

int main() {
    Library library;
    cout << "Welcome to the Library Management System.\n";
    if (library.load()) {
        cout << "Loaded " << library.bookCount() << " book title(s) and "
             << library.memberCount() << " member(s) from saved data.\n";
    } else {
        cout << "No saved data found. Choose option 13 to load sample "
                "data, or start adding books and members.\n";
    }

    int choice;
    do {
        printMenu();
        choice = readInt("Enter your choice: ", 0, 13);

        switch (choice) {
            case 1:
                addBook(library);
                break;
            case 2:
                library.displayBooks();
                break;
            case 3: {
                string keyword =
                    readText("\nSearch by title, author, category or ISBN: ");
                library.searchBooks(keyword);
                break;
            }
            case 4:
                addMember(library);
                break;
            case 5:
                library.displayMembers();
                break;
            case 6: {
                int memberId = readInt("\nEnter member ID: ", 1, 999999);
                string isbn = readText("Enter book ISBN: ");
                cout << '\n' << library.issueBook(memberId, isbn) << '\n';
                break;
            }
            case 7: {
                int memberId = readInt("\nEnter member ID: ", 1, 999999);
                string isbn = readText("Enter book ISBN: ");
                int daysKept =
                    readInt("How many days was the book kept? ", 0, 3650);
                cout << '\n'
                     << library.returnBook(memberId, isbn, daysKept) << '\n';
                break;
            }
            case 8: {
                int memberId = readInt("\nEnter member ID: ", 1, 999999);
                library.displayMemberLoans(memberId);
                break;
            }
            case 9: {
                string isbn = readText("\nEnter ISBN of the book to remove: ");
                if (confirm("Remove this book? (yes/no): ")) {
                    cout << '\n' << library.removeBook(isbn) << '\n';
                } else {
                    cout << "Cancelled.\n";
                }
                break;
            }
            case 10: {
                int memberId =
                    readInt("\nEnter ID of the member to remove: ", 1, 999999);
                if (confirm("Remove this member? (yes/no): ")) {
                    cout << '\n' << library.removeMember(memberId) << '\n';
                } else {
                    cout << "Cancelled.\n";
                }
                break;
            }
            case 11:
                library.displayStatistics();
                break;
            case 12:
                showStaff();
                break;
            case 13:
                if (library.bookCount() == 0 && library.memberCount() == 0) {
                    library.loadSampleData();
                    cout << "\nSample data loaded.\n";
                    library.displayBooks();
                } else if (confirm(
                               "\nThis replaces current data with sample "
                               "data. Continue? (yes/no): ")) {
                    library.loadSampleData();
                    cout << "\nSample data loaded.\n";
                    library.displayBooks();
                } else {
                    cout << "Cancelled.\n";
                }
                break;
            case 0:
                library.save();
                cout << "\nData saved. Thank you for using the Library "
                        "Management System.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
