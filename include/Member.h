#pragma once
#include "Person.h"
#include <vector>

class Member : public Person {
public:
    Member(std::string name, int id, std::string email, std::string password="");
    ~Member() override;

    std::string role() const override;

    void borrowBookId(int bookId);
    void returnBookId(int bookId);
    const std::vector<int>& borrowed() const;

    bool checkPassword(const std::string &pw) const;
    std::string password() const;

private:
    std::vector<int> borrowedBooks_;
    std::string password_;
};
