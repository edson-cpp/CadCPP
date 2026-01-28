#pragma once
#ifndef PRODUCTS_HPP
#define PRODUCTS_HPP
#include <string>
#include <vector>
#include "sqlite_modern_cpp.h"

struct Product {
    int id;
    std::string description;
    std::string unity;
    float price;

    std::string toString() const;
};

class Products {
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
    Products();
    std::vector<Product> ListRecords(int id = 0, bool print = true);
    void Functions();
    ~Products();
};

#endif //PRODUCTS_HPP