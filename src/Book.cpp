#include "../include/Book.h"
#include <sstream>

#include <utility>

Book::Book(int id, const std::string &title, const std::string &author, const std::string &category, int copies)
    : id_(id), title_(title), author_(author), category_(category), totalCopies_(copies), availableCopies_(copies) {}

int Book::id() const { return id_; }
std::string Book::title() const { return title_; }
std::string Book::author() const { return author_; }
int Book::totalCopies() const { return totalCopies_; }
int Book::availableCopies() const { return availableCopies_; }

std::string Book::category() const { return category_; }

bool Book::borrow() {
    if (availableCopies_ <= 0) return false;
    --availableCopies_;
    return true;
}

bool Book::returned() {
    if (availableCopies_ >= totalCopies_) return false;
    ++availableCopies_;
    return true;
}

void Book::setAvailableCopies(int n) {
    availableCopies_ = n;
}

std::string Book::serialize() const {
    // id|title|author|category|total|available
    std::ostringstream oss;
    oss << id_ << '|' << title_ << '|' << author_ << '|' << category_ << '|' << totalCopies_ << '|' << availableCopies_;
    return oss.str();
}

Book Book::deserialize(const std::string &line) {
    std::istringstream iss(line);
    std::string token;
    int id = 0;
    std::string title, author, category;
    int total = 0, avail = 0;

    std::getline(iss, token, '|'); id = std::stoi(token);
    std::getline(iss, title, '|');
    std::getline(iss, author, '|');
    std::getline(iss, category, '|');
    std::getline(iss, token, '|'); total = std::stoi(token);
    std::getline(iss, token, '|'); avail = std::stoi(token);

    Book b(id, title, author, category, total);
    b.setAvailableCopies(avail);
    return b;
}
