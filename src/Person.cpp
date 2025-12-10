#include "../include/Person.h"

Person::Person(std::string name, int id, std::string email)
    : name_(std::move(name)), id_(id), email_(std::move(email)) {}

Person::~Person() = default;

std::string Person::name() const { return name_; }
int Person::id() const { return id_; }
std::string Person::email() const { return email_; }
