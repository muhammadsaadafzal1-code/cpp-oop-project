#pragma once

#include <string>
#include <vector>

#include "Person.h"

// A library member. Students may borrow 3 books, faculty members 5,
// which shows behaviour changing through an overridden virtual function.
class Member : public Person {
private:
    std::string membershipType;  // "Student" or "Faculty"
    std::vector<std::string> borrowedIsbns;

public:
    Member(int id, std::string name, std::string email,
           std::string membershipType);

    std::string role() const override;
    void display() const override;

    const std::string& getMembershipType() const;
    const std::vector<std::string>& getBorrowedIsbns() const;
    int borrowingLimit() const;
    bool canBorrowMore() const;
    bool hasBorrowed(const std::string& isbn) const;
    bool borrowBook(const std::string& isbn);
    bool returnBook(const std::string& isbn);
};

// A librarian is also a Person, but cannot borrow books.
class Librarian : public Person {
private:
    std::string shift;

public:
    Librarian(int id, std::string name, std::string email, std::string shift);
    std::string role() const override;
    void display() const override;
};
