#pragma once

#include <string>

// Abstract base class: every person in the library system has an id,
// a name and an email. Derived classes must say what their role is,
// which is how this project demonstrates inheritance and polymorphism.
class Person {
protected:
    int id;
    std::string name;
    std::string email;

public:
    Person(int id, std::string name, std::string email);
    virtual ~Person() = default;

    int getId() const;
    const std::string& getName() const;
    const std::string& getEmail() const;

    // Pure virtual function -> Person cannot be instantiated directly.
    virtual std::string role() const = 0;
    virtual void display() const;
};
