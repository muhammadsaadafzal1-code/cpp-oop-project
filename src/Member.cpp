#include "Member.h"

#include <algorithm>
#include <iostream>
#include <utility>

Member::Member(int id, std::string name, std::string email,
               std::string membershipType)
    : Person(id, std::move(name), std::move(email)),
      membershipType(std::move(membershipType)) {}

std::string Member::role() const { return membershipType + " Member"; }

void Member::display() const {
    Person::display();
    std::cout << " | Borrowed: " << borrowedIsbns.size() << '/'
              << borrowingLimit();
}

const std::string& Member::getMembershipType() const { return membershipType; }

const std::vector<std::string>& Member::getBorrowedIsbns() const {
    return borrowedIsbns;
}

int Member::borrowingLimit() const {
    return membershipType == "Faculty" ? 5 : 3;
}

bool Member::canBorrowMore() const {
    return static_cast<int>(borrowedIsbns.size()) < borrowingLimit();
}

bool Member::hasBorrowed(const std::string& isbn) const {
    return std::find(borrowedIsbns.begin(), borrowedIsbns.end(), isbn) !=
           borrowedIsbns.end();
}

bool Member::borrowBook(const std::string& isbn) {
    if (!canBorrowMore() || hasBorrowed(isbn)) return false;
    borrowedIsbns.push_back(isbn);
    return true;
}

bool Member::returnBook(const std::string& isbn) {
    auto it = std::find(borrowedIsbns.begin(), borrowedIsbns.end(), isbn);
    if (it == borrowedIsbns.end()) return false;
    borrowedIsbns.erase(it);
    return true;
}

Librarian::Librarian(int id, std::string name, std::string email,
                     std::string shift)
    : Person(id, std::move(name), std::move(email)),
      shift(std::move(shift)) {}

std::string Librarian::role() const { return "Librarian"; }

void Librarian::display() const {
    Person::display();
    std::cout << " | Shift: " << shift;
}
