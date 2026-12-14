#pragma once

#include <string>

// Encapsulation: all data members are private and are only changed
// through controlled member functions such as issueCopy()/returnCopy().
class Book {
private:
    std::string isbn;
    std::string title;
    std::string author;
    std::string category;
    int totalCopies;
    int availableCopies;

public:
    Book(std::string isbn, std::string title, std::string author,
         std::string category, int totalCopies);
    Book(std::string isbn, std::string title, std::string author,
         std::string category, int totalCopies, int availableCopies);

    const std::string& getIsbn() const;
    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    const std::string& getCategory() const;
    int getTotalCopies() const;
    int getAvailableCopies() const;
    bool isAvailable() const;

    bool issueCopy();    // false when no copy is available
    bool returnCopy();   // false when every copy is already back
    void display() const;
};
