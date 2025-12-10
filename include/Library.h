#pragma once
#include "Book.h"
#include "Person.h"
#include <ctime>
#include <map>
#include <memory>
#include <vector>
#include <string>

class Person;

class Library {
public:
    Library();

    // Persistence
    bool save(const std::string &dir = "data") const;
    bool load(const std::string &dir = "data");

    // Books
    bool addBook(const Book &book);
    bool removeBook(int bookId);
    std::vector<Book> searchByTitle(const std::string &keyword) const;
    std::vector<Book> searchByAuthor(const std::string &keyword) const;
    std::vector<Book> searchByCategory(const std::string &keyword) const;
    // returns {success, message}. message is non-empty on failure (explains reason)
    std::pair<bool, std::string> borrowBook(int memberId, int bookId);
    std::pair<bool, std::string> returnBook(int memberId, int bookId);

    // Borrowed listing
    struct BorrowRecord {
        int bookId;
        int memberId;
        std::time_t borrowTime;
        std::time_t dueTime;
    };

    std::vector<BorrowRecord> listBorrowed() const;

    // fine rate per day
    double finePerDay() const;
    void setFinePerDay(double v);

    // loan duration (days)
    int loanDays() const;
    void setLoanDays(int days);

    // Users
    bool addUser(std::shared_ptr<Person> user);
    bool removeUser(int userId);

    std::shared_ptr<Person> getUser(int userId) const;
    std::vector<std::shared_ptr<Person>> listAllUsers() const;
    std::vector<std::shared_ptr<Person>> listMembers() const;

    void listAllBooks() const;

private:
    std::map<int, Book> books_;
    std::map<int, std::shared_ptr<Person>> users_;
    std::vector<BorrowRecord> records_;
    double finePerDay_ = 1.0; // default 1 unit per day
    int loanDays_ = 14; // default loan duration (days)
};
