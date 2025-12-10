#include "../include/Librarian.h"

Librarian::Librarian(std::string name, int id, std::string email)
    : Person(std::move(name), id, std::move(email)) {}

Librarian::~Librarian() = default;

std::string Librarian::role() const { return "Librarian"; }
