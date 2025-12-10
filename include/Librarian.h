#pragma once
#include "Person.h"
#include <string>

class Library;

class Librarian : public Person {
public:
    Librarian(std::string name, int id, std::string email);
    ~Librarian() override;

    std::string role() const override;

    // librarian-level operations will be invoked on Library instance
};
