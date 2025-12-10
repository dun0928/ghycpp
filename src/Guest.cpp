#include "../include/Guest.h"

Guest::Guest(std::string name, int id, std::string email)
    : Person(std::move(name), id, std::move(email)) {}

Guest::~Guest() = default;

std::string Guest::role() const { return "Guest"; }
