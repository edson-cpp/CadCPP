#pragma once
#ifndef CUSTOMERS_HPP
#define CUSTOMERS_HPP
#include <string>
#include <vector>
#include "sqlite_modern_cpp.h"

struct Customer {
    int id;
    std::string name;
    std::string street;
    std::string numb;
    std::string zipcode;
    std::string state;
    std::string city;
    std::string district;
    std::string phone;
    std::string ssn;
    std::string email;

    std::string toString() const;
};

class Customers {
private:
    sqlite::database db;
    std::string query;
    int op{};
    void Register();
    void Change();
    void Delete();
    void Select();
    void Export();
public:
    Customers();
    std::vector<Customer> ListRecords(int id = 0, bool print = true);
    void Functions();
    ~Customers();
};

#endif //CUSTOMERS_HPP