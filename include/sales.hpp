#pragma once
#ifndef SALES_HPP
#define SALES_HPP
#include <string>
#include <vector>
#include "sqlite_modern_cpp.h"

struct Sale {
    int id;
    std::string customer_name;
    std::string date_sale;
    float total_sale;

    std::string toString() const;
};

struct SaleProducts {
    int id;
    std::string product_description;
    float price;
    float qtty;
    float total_item;

    std::string toString() const;
};

class Sales {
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
    Sales();
    std::vector<Sale> ListSales(int id = 0, bool print = true);
    std::vector<SaleProducts> ListSaleProducts(int id = 0, bool print = true);
    void Functions();
    ~Sales();
};

#endif //SALES_HPP
