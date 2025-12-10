#include "../include/Library.h"
#include "../include/Member.h"
#include "../include/Librarian.h"
#include "../include/Guest.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <filesystem>
#include <cmath>

namespace fs = std::filesystem;

Library::Library() = default;

bool Library::addBook(const Book &book) {
    if (books_.count(book.id())) return false;
    books_.emplace(book.id(), book);
    return true;
}

bool Library::removeBook(int bookId) {
    // don't remove if any outstanding borrow records for this book
    for (const auto &r : records_) if (r.bookId == bookId) return false;
    return books_.erase(bookId) > 0;
}

std::vector<Book> Library::searchByTitle(const std::string &keyword) const {
    std::vector<Book> res;
    for (const auto &p : books_) {
        if (p.second.title().find(keyword) != std::string::npos) res.push_back(p.second);
    }
    return res;
}

std::vector<Book> Library::searchByAuthor(const std::string &keyword) const {
    std::vector<Book> res;
    for (const auto &p : books_) {
        if (p.second.author().find(keyword) != std::string::npos) res.push_back(p.second);
    }
    return res;
}

std::vector<Book> Library::searchByCategory(const std::string &keyword) const {
    std::vector<Book> res;
    for (const auto &p : books_) {
        if (p.second.category().find(keyword) != std::string::npos) res.push_back(p.second);
    }
    return res;
}

bool Library::addUser(std::shared_ptr<Person> user) {
    if (users_.count(user->id())) return false;
    users_.emplace(user->id(), user);
    return true;
}

bool Library::removeUser(int userId) {
    // don't remove user with outstanding borrows
    for (const auto &r : records_) if (r.memberId == userId) return false;
    return users_.erase(userId) > 0;
}

std::shared_ptr<Person> Library::getUser(int userId) const {
    auto it = users_.find(userId);
    if (it == users_.end()) return {};
    return it->second;
}

std::vector<std::shared_ptr<Person>> Library::listAllUsers() const {
    std::vector<std::shared_ptr<Person>> res;
    for (const auto &p : users_) res.push_back(p.second);
    return res;
}

std::vector<std::shared_ptr<Person>> Library::listMembers() const {
    std::vector<std::shared_ptr<Person>> res;
    for (const auto &p : users_) {
        if (p.second->role() == "Member") res.push_back(p.second);
    }
    return res;
}

std::pair<bool, std::string> Library::borrowBook(int memberId, int bookId) {
    auto ub = users_.find(memberId);
    if (ub == users_.end()) return {false, "借阅失败：用户不存在"};
    auto it = books_.find(bookId);
    if (it == books_.end()) return {false, "借阅失败：图书不存在"};

    // only Member can borrow
    Member *m = dynamic_cast<Member*>(ub->second.get());
    if (!m) return {false, "借阅失败：当前用户没有借阅权限（不是会员）"};

    if (it->second.availableCopies() <= 0) return {false, "借阅失败：无可用副本"};

    if (!it->second.borrow()) return {false, "借阅失败：无法减少库存"}; // decrement available

    // create borrow record: loanDays_ days (configurable)
    using namespace std::chrono;
    auto now = system_clock::to_time_t(system_clock::now());
    auto due = system_clock::to_time_t(system_clock::now() + hours(24*loanDays_));
    BorrowRecord rec{bookId, memberId, now, due};
    records_.push_back(rec);
    m->borrowBookId(bookId);
    return {true, "借阅成功"};
}

std::pair<bool, std::string> Library::returnBook(int memberId, int bookId) {
    auto itrec = std::find_if(records_.begin(), records_.end(), [&](const BorrowRecord &r){
        return r.bookId == bookId && r.memberId == memberId;
    });
    if (itrec == records_.end()) return {false, "归还失败：找不到对应借阅记录"};

    auto it = books_.find(bookId);
    if (it == books_.end()) return {false, "归还失败：图书信息不存在"};
    if (!it->second.returned()) return {false, "归还失败：无法增加可用副本（可能数据不一致）"};

    // compute fine (informational)
    double fine = 0.0;
    auto &r = *itrec;
    auto now = std::time(nullptr);
    if (now > r.dueTime) {
        long days = (long)std::ceil(double(now - r.dueTime) / 86400.0);
        fine = days * finePerDay_;
    }

    // remove record
    records_.erase(itrec);

    // remove from member borrowed list
    auto ub = users_.find(memberId);
    if (ub != users_.end()) {
        Member *m = dynamic_cast<Member*>(ub->second.get());
        if (m) m->returnBookId(bookId);
    }

    if (fine > 0.0) {
        std::ostringstream oss; oss << "归还成功，逾期罚款: " << fine; return {true, oss.str()};
    }
    return {true, "归还成功"};
}

std::vector<Library::BorrowRecord> Library::listBorrowed() const {
    return records_;
}

double Library::finePerDay() const { return finePerDay_; }
void Library::setFinePerDay(double v) { finePerDay_ = v; }

int Library::loanDays() const { return loanDays_; }
void Library::setLoanDays(int days) { if (days > 0) loanDays_ = days; }

void Library::listAllBooks() const {
    if (books_.empty()) {
        std::cout << "当前无图书。\n";
        return;
    }
    // header
    std::cout << "ID\t书名\t作者\t类型\t可用/总数\n";
    for (const auto &p : books_) {
        const Book &b = p.second;
        std::cout << b.id() << '\t' << b.title() << '\t' << b.author() << '\t' << b.category()
                  << '\t' << b.availableCopies() << '/' << b.totalCopies() << "\n";
    }
}

// Persistence: save/load books, users, records
bool Library::save(const std::string &dir) const {
    try {
        fs::create_directories(dir);
        std::ofstream fb(dir + "/books.txt");
        for (const auto &p : books_) fb << p.second.serialize() << "\n";

        std::ofstream fu(dir + "/users.txt");
        for (const auto &p : users_) {
            auto &u = p.second;
            // id|name|email|role|password (password empty for non-members)
            std::string pw = "";
            if (u->role() == "Member") {
                Member *m = dynamic_cast<Member*>(u.get());
                if (m) pw = m->password();
            }
            fu << u->id() << '|' << u->name() << '|' << u->email() << '|' << u->role() << '|' << pw << '\n';
        }

        std::ofstream fr(dir + "/records.txt");
        for (const auto &r : records_) {
            fr << r.bookId << '|' << r.memberId << '|' << r.borrowTime << '|' << r.dueTime << '\n';
        }

        std::ofstream fc(dir + "/config.txt");
        // save fine per day and loan days
        fc << finePerDay_ << '\n';
        fc << loanDays_ << '\n';

        return true;
    } catch (...) {
        return false;
    }
}

bool Library::load(const std::string &dir) {
    try {
        books_.clear(); users_.clear(); records_.clear();
        std::ifstream fb(dir + "/books.txt");
        if (fb) {
            std::string line;
            while (std::getline(fb, line)) {
                if (line.empty()) continue;
                Book b = Book::deserialize(line);
                books_.emplace(b.id(), b);
            }
        }

        std::ifstream fu(dir + "/users.txt");
        if (fu) {
            std::string line;
            while (std::getline(fu, line)) {
                if (line.empty()) continue;
                std::istringstream iss(line);
                std::string token;
                std::getline(iss, token, '|'); int id = std::stoi(token);
                std::string name, email, role;
                std::getline(iss, name, '|');
                std::getline(iss, email, '|');
                std::getline(iss, role, '|');
                std::string pw;
                // read remaining token as password (may be empty)
                std::getline(iss, pw);

                if (role == "Member") users_.emplace(id, std::make_shared<Member>(name, id, email, pw));
                else if (role == "Librarian") users_.emplace(id, std::make_shared<Librarian>(name, id, email));
                else users_.emplace(id, std::make_shared<Guest>(name, id, email));
            }
        }

        std::ifstream fr(dir + "/records.txt");
        if (fr) {
            std::string line;
            while (std::getline(fr, line)) {
                if (line.empty()) continue;
                std::istringstream iss(line);
                std::string token;
                BorrowRecord r{};
                std::getline(iss, token, '|'); r.bookId = std::stoi(token);
                std::getline(iss, token, '|'); r.memberId = std::stoi(token);
                std::getline(iss, token, '|'); r.borrowTime = std::stoll(token);
                std::getline(iss, token, '|'); r.dueTime = std::stoll(token);
                records_.push_back(r);
                // restore member borrowed list
                auto it = users_.find(r.memberId);
                if (it != users_.end()) {
                    Member *m = dynamic_cast<Member*>(it->second.get());
                    if (m) m->borrowBookId(r.bookId);
                }
            }
        }

        std::ifstream fc(dir + "/config.txt");
        if (fc) {
            fc >> finePerDay_;
            // try read loanDays if present
            if (!(fc >> loanDays_)) {
                // leave default if unable to read
            }
        }

        return true;
    } catch (...) {
        return false;
    }
}
