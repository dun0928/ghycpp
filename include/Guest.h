#pragma once
#include "Person.h"
#include <string>

class Guest : public Person {
public:
    Guest(std::string name, int id, std::string email);
    ~Guest() override;

    std::string role() const override;
};
