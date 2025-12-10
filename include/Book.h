#pragma once
#include <string>

class Book {
    int id_;
    std::string title_;
    std::string author_;
    std::string category_;
    int totalCopies_;
    int availableCopies_;
public:
    Book() = default;
    Book(int id, const std::string &title, const std::string &author, const std::string &category = "", int copies = 1);

    int id() const;
    std::string title() const;
    std::string author() const;
    int totalCopies() const;
    int availableCopies() const;

    std::string category() const;

    bool borrow();
    bool returned();

    void setAvailableCopies(int n);

    // simple text serialization
    std::string serialize() const;
    static Book deserialize(const std::string &line);
};
