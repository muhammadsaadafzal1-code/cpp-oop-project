#include "Library.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

namespace {

std::string toLower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char c) {
                       return static_cast<char>(std::tolower(c));
                   });
    return text;
}

std::vector<std::string> split(const std::string& line, char separator) {
    std::vector<std::string> parts;
    std::stringstream stream(line);
    std::string part;
    while (std::getline(stream, part, separator)) parts.push_back(part);
    return parts;
}

void printBookHeader() {
    std::cout << std::left << std::setw(16) << "ISBN" << std::setw(34)
              << "Title" << std::setw(22) << "Author" << std::setw(16)
              << "Category" << std::right << std::setw(10) << "Available"
              << '\n'
              << std::string(98, '-') << '\n';
}

}  // namespace

Library::Library(std::string booksFile, std::string membersFile)
    : booksFile(std::move(booksFile)), membersFile(std::move(membersFile)) {}

Book* Library::findBook(const std::string& isbn) {
    for (Book& book : books) {
        if (book.getIsbn() == isbn) return &book;
    }
    return nullptr;
}

const Book* Library::findBook(const std::string& isbn) const {
    for (const Book& book : books) {
        if (book.getIsbn() == isbn) return &book;
    }
    return nullptr;
}

Member* Library::findMember(int memberId) {
    for (Member& member : members) {
        if (member.getId() == memberId) return &member;
    }
    return nullptr;
}

const Member* Library::findMember(int memberId) const {
    for (const Member& member : members) {
        if (member.getId() == memberId) return &member;
    }
    return nullptr;
}

std::string Library::addBook(const Book& book) {
    if (findBook(book.getIsbn()) != nullptr) {
        return "A book with ISBN " + book.getIsbn() + " already exists.";
    }
    books.push_back(book);
    save();
    return "Book added successfully: " + book.getTitle();
}

std::string Library::addMember(const Member& member) {
    if (findMember(member.getId()) != nullptr) {
        return "A member with ID " + std::to_string(member.getId()) +
               " already exists.";
    }
    members.push_back(member);
    save();
    return "Member added successfully: " + member.getName() + " (" +
           member.role() + ")";
}

std::string Library::issueBook(int memberId, const std::string& isbn) {
    Member* member = findMember(memberId);
    if (member == nullptr) return "No member found with that ID.";

    Book* book = findBook(isbn);
    if (book == nullptr) return "No book found with that ISBN.";
    if (!book->isAvailable()) {
        return "Sorry, every copy of \"" + book->getTitle() +
               "\" is currently issued.";
    }
    if (member->hasBorrowed(isbn)) {
        return member->getName() + " has already borrowed this book.";
    }
    if (!member->canBorrowMore()) {
        return member->getName() + " has reached the borrowing limit of " +
               std::to_string(member->borrowingLimit()) + " books.";
    }
    if (!member->borrowBook(isbn) || !book->issueCopy()) {
        return "The book could not be issued.";
    }
    save();
    return "\"" + book->getTitle() + "\" issued to " + member->getName() +
           ". Please return it within " + std::to_string(LOAN_DAYS) +
           " days.";
}

std::string Library::returnBook(int memberId, const std::string& isbn,
                                int daysKept) {
    Member* member = findMember(memberId);
    if (member == nullptr) return "No member found with that ID.";

    Book* book = findBook(isbn);
    if (book == nullptr) return "No book found with that ISBN.";
    if (!member->returnBook(isbn)) {
        return member->getName() + " has not borrowed this book.";
    }
    book->returnCopy();
    save();

    std::string message =
        "\"" + book->getTitle() + "\" returned by " + member->getName() + ".";
    if (daysKept > LOAN_DAYS) {
        int overdueDays = daysKept - LOAN_DAYS;
        int fine = overdueDays * FINE_PER_DAY;
        message += " It was " + std::to_string(overdueDays) +
                   " day(s) overdue, so the fine is Rs. " +
                   std::to_string(fine) + ".";
    } else {
        message += " Returned on time, no fine.";
    }
    return message;
}

std::string Library::removeBook(const std::string& isbn) {
    Book* book = findBook(isbn);
    if (book == nullptr) return "No book found with that ISBN.";
    if (book->getAvailableCopies() < book->getTotalCopies()) {
        return "This book cannot be removed while a copy is issued.";
    }
    std::string title = book->getTitle();
    books.erase(std::remove_if(books.begin(), books.end(),
                               [&](const Book& b) {
                                   return b.getIsbn() == isbn;
                               }),
                books.end());
    save();
    return "Book removed: " + title;
}

std::string Library::removeMember(int memberId) {
    Member* member = findMember(memberId);
    if (member == nullptr) return "No member found with that ID.";
    if (!member->getBorrowedIsbns().empty()) {
        return "This member cannot be removed until every borrowed book "
               "is returned.";
    }
    std::string name = member->getName();
    members.erase(std::remove_if(members.begin(), members.end(),
                                 [&](const Member& m) {
                                     return m.getId() == memberId;
                                 }),
                  members.end());
    save();
    return "Member removed: " + name;
}

void Library::displayBooks() const {
    if (books.empty()) {
        std::cout << "\nNo books in the library yet.\n";
        return;
    }
    std::cout << '\n';
    printBookHeader();
    for (const Book& book : books) book.display();
    std::cout << "\nTotal titles: " << books.size() << '\n';
}

void Library::displayMembers() const {
    if (members.empty()) {
        std::cout << "\nNo members registered yet.\n";
        return;
    }
    std::cout << '\n';
    for (const Member& member : members) {
        member.display();
        std::cout << '\n';
    }
    std::cout << "\nTotal members: " << members.size() << '\n';
}

void Library::searchBooks(const std::string& keyword) const {
    std::string needle = toLower(keyword);
    bool found = false;
    std::cout << '\n';
    printBookHeader();
    for (const Book& book : books) {
        if (toLower(book.getTitle()).find(needle) != std::string::npos ||
            toLower(book.getAuthor()).find(needle) != std::string::npos ||
            toLower(book.getCategory()).find(needle) != std::string::npos ||
            toLower(book.getIsbn()).find(needle) != std::string::npos) {
            book.display();
            found = true;
        }
    }
    if (!found) std::cout << "No book matched your search.\n";
}

void Library::displayMemberLoans(int memberId) const {
    const Member* member = findMember(memberId);
    if (member == nullptr) {
        std::cout << "\nNo member found with that ID.\n";
        return;
    }
    std::cout << '\n';
    member->display();
    std::cout << "\n\nBorrowed books:\n";
    if (member->getBorrowedIsbns().empty()) {
        std::cout << "  (none)\n";
        return;
    }
    for (const std::string& isbn : member->getBorrowedIsbns()) {
        const Book* book = findBook(isbn);
        std::cout << "  - " << isbn;
        if (book != nullptr) std::cout << "  " << book->getTitle();
        std::cout << '\n';
    }
}

void Library::displayStatistics() const {
    int totalCopies = 0, availableCopies = 0, issuedCopies = 0;
    for (const Book& book : books) {
        totalCopies += book.getTotalCopies();
        availableCopies += book.getAvailableCopies();
    }
    issuedCopies = totalCopies - availableCopies;

    int students = 0, faculty = 0;
    for (const Member& member : members) {
        if (member.getMembershipType() == "Faculty") {
            faculty++;
        } else {
            students++;
        }
    }

    std::cout << "\n========== Library Statistics ==========\n"
              << "Book titles       : " << books.size() << '\n'
              << "Total copies      : " << totalCopies << '\n'
              << "Available copies  : " << availableCopies << '\n'
              << "Issued copies     : " << issuedCopies << '\n'
              << "Members           : " << members.size() << " (" << students
              << " students, " << faculty << " faculty)\n"
              << "Loan period       : " << LOAN_DAYS << " days\n"
              << "Overdue fine      : Rs. " << FINE_PER_DAY << " per day\n";
}

void Library::loadSampleData() {
    books = {
        Book("9780131103627", "The C Programming Language", "Kernighan & Ritchie", "Programming", 4),
        Book("9780321563842", "The C++ Programming Language", "Bjarne Stroustrup", "Programming", 3),
        Book("9780132350884", "Clean Code", "Robert C. Martin", "Software Engg.", 2),
        Book("9780262033848", "Introduction to Algorithms", "Cormen et al.", "Algorithms", 3),
        Book("9780134685991", "Effective Modern C++", "Scott Meyers", "Programming", 2),
        Book("9780073523323", "Database System Concepts", "Silberschatz et al.", "Databases", 2),
    };
    members = {
        Member(1, "Muhammad Saad Afzal", "muhammadsaadafzal1@gmail.com", "Student"),
        Member(2, "Fatima Noor", "fatima.noor@example.com", "Student"),
        Member(3, "Dr. Ahmed Raza", "ahmed.raza@example.com", "Faculty"),
    };
    save();
}

bool Library::save() const {
    std::ofstream bookStream(booksFile);
    std::ofstream memberStream(membersFile);
    if (!bookStream || !memberStream) return false;

    for (const Book& book : books) {
        bookStream << book.getIsbn() << '|' << book.getTitle() << '|'
                   << book.getAuthor() << '|' << book.getCategory() << '|'
                   << book.getTotalCopies() << '|'
                   << book.getAvailableCopies() << '\n';
    }
    for (const Member& member : members) {
        memberStream << member.getId() << '|' << member.getName() << '|'
                     << member.getEmail() << '|'
                     << member.getMembershipType() << '|';
        const auto& borrowed = member.getBorrowedIsbns();
        for (size_t i = 0; i < borrowed.size(); i++) {
            if (i > 0) memberStream << ';';
            memberStream << borrowed[i];
        }
        memberStream << '\n';
    }
    return true;
}

bool Library::load() {
    std::ifstream bookStream(booksFile);
    std::ifstream memberStream(membersFile);
    if (!bookStream && !memberStream) return false;

    books.clear();
    members.clear();

    std::string line;
    while (std::getline(bookStream, line)) {
        if (line.empty()) continue;
        auto parts = split(line, '|');
        if (parts.size() != 6) continue;
        try {
            books.emplace_back(parts[0], parts[1], parts[2], parts[3],
                               std::stoi(parts[4]), std::stoi(parts[5]));
        } catch (...) {
            continue;
        }
    }
    while (std::getline(memberStream, line)) {
        if (line.empty()) continue;
        auto parts = split(line, '|');
        if (parts.size() < 4) continue;
        try {
            Member member(std::stoi(parts[0]), parts[1], parts[2], parts[3]);
            if (parts.size() == 5 && !parts[4].empty()) {
                for (const std::string& isbn : split(parts[4], ';')) {
                    // borrowBook() enforces the limit; temporarily bypass
                    // it is unnecessary because saved data already obeyed it.
                    member.borrowBook(isbn);
                }
            }
            members.push_back(member);
        } catch (...) {
            continue;
        }
    }
    return true;
}

size_t Library::bookCount() const { return books.size(); }
size_t Library::memberCount() const { return members.size(); }
