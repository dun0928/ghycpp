#include "../include/Member.h"
#include <algorithm>

Member::Member(std::string name, int id, std::string email, std::string password)
    : Person(std::move(name), id, std::move(email)), password_(std::move(password)) {}

Member::~Member() = default;

std::string Member::role() const { return "Member"; }

void Member::borrowBookId(int bookId) { borrowedBooks_.push_back(bookId); }

void Member::returnBookId(int bookId) {
    auto it = std::find(borrowedBooks_.begin(), borrowedBooks_.end(), bookId);
    if (it != borrowedBooks_.end()) borrowedBooks_.erase(it);
}

const std::vector<int>& Member::borrowed() const { return borrowedBooks_; }

bool Member::checkPassword(const std::string &pw) const {
    return pw == password_;
}

std::string Member::password() const { return password_; }
