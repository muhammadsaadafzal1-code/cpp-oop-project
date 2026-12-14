#pragma once

#include <string>
#include <vector>

#include "Book.h"
#include "Member.h"

// The Library class composes Book and Member objects and contains all
// the business rules: issuing, returning, fines and file persistence.
class Library {
private:
    std::vector<Book> books;
    std::vector<Member> members;
    std::string booksFile;
    std::string membersFile;

    Book* findBook(const std::string& isbn);
    const Book* findBook(const std::string& isbn) const;
    Member* findMember(int memberId);
    const Member* findMember(int memberId) const;

public:
    explicit Library(std::string booksFile = "books.txt",
                     std::string membersFile = "members.txt");

    // Each operation returns a human-readable result message.
    std::string addBook(const Book& book);
    std::string addMember(const Member& member);
    std::string issueBook(int memberId, const std::string& isbn);
    std::string returnBook(int memberId, const std::string& isbn,
                           int daysKept);
    std::string removeBook(const std::string& isbn);
    std::string removeMember(int memberId);

    void displayBooks() const;
    void displayMembers() const;
    void searchBooks(const std::string& keyword) const;
    void displayMemberLoans(int memberId) const;
    void displayStatistics() const;

    void loadSampleData();
    bool save() const;
    bool load();

    size_t bookCount() const;
    size_t memberCount() const;

    static const int LOAN_DAYS = 14;
    static const int FINE_PER_DAY = 10;  // rupees per overdue day
};
