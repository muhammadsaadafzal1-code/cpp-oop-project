#include "Book.h"

#include <iomanip>
#include <iostream>
#include <utility>

Book::Book(std::string isbn, std::string title, std::string author,
           std::string category, int totalCopies)
    : Book(std::move(isbn), std::move(title), std::move(author),
           std::move(category), totalCopies, totalCopies) {}

Book::Book(std::string isbn, std::string title, std::string author,
           std::string category, int totalCopies, int availableCopies)
    : isbn(std::move(isbn)),
      title(std::move(title)),
      author(std::move(author)),
      category(std::move(category)),
      totalCopies(totalCopies < 0 ? 0 : totalCopies),
      availableCopies(availableCopies < 0 ? 0 : availableCopies) {
    if (this->availableCopies > this->totalCopies) {
        this->availableCopies = this->totalCopies;
    }
}

const std::string& Book::getIsbn() const { return isbn; }
const std::string& Book::getTitle() const { return title; }
const std::string& Book::getAuthor() const { return author; }
const std::string& Book::getCategory() const { return category; }
int Book::getTotalCopies() const { return totalCopies; }
int Book::getAvailableCopies() const { return availableCopies; }
bool Book::isAvailable() const { return availableCopies > 0; }

bool Book::issueCopy() {
    if (availableCopies <= 0) return false;
    availableCopies--;
    return true;
}

bool Book::returnCopy() {
    if (availableCopies >= totalCopies) return false;
    availableCopies++;
    return true;
}

void Book::display() const {
    std::cout << std::left << std::setw(16) << isbn << std::setw(34) << title
              << std::setw(22) << author << std::setw(16) << category
              << std::right << std::setw(6) << availableCopies << '/'
              << totalCopies << '\n';
}
