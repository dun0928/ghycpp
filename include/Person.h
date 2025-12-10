#pragma once
#include <string>

class Person {
protected:
    std::string name_;
    int id_;
    std::string email_;
public:
    Person(std::string name, int id, std::string email);
    virtual ~Person();

    std::string name() const;
    int id() const;
    std::string email() const;

    virtual std::string role() const = 0;
};
