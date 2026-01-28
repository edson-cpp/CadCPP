#pragma once
#ifndef ACCOUNTS_HPP
#define ACCOUNTS_HPP
#include <string>
#include <vector>
#include "sqlite_modern_cpp.h"

struct Account {
    int id;
    std::string description;
    std::string agency;
    std::string numb;

    std::string toString() const;
};

class Accounts {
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
    Accounts();
    std::vector<Account> ListRecords(int id = 0, bool print = true);
    void Functions();
    ~Accounts();
};

#endif //ACCOUNTS_HPP