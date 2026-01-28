#include <iostream>
#include "useful.hpp"
#include "products.hpp"
#include <print>
#include <format>

Products::Products() : db("regcpp.db") {
    std::println("Database opened successfully.");
}

std::vector<Product> Products::ListRecords(int id, bool print){
    std::vector<Product> products;

    try {
        query = "Select id, description, unity, price From products";
        if(id != 0) query += " Where id = ?";

        auto callback = [&](int cid, std::string description, std::string unity, float price) {
                products.push_back({cid, description, unity, price});
            };

        if(id == 0){
            db << query >> callback;
        } else {
            db << query << id >> callback;
        };

        if (products.empty()) {
            std::println("{0}\nNo records!\n{0}", std::string(40, '-'));
            return products;
        }

        if (print) {
            std::println("\n{}", std::string(40, '-'));
            for (const auto& c : products) {
                std::println("{0} | {1} | {2} | {3}", 
                    c.id, c.description, c.unity, c.price);
            }
            std::println("{}\n", std::string(40, '-'));
        }
    } catch(const std::exception& e) {
        std::println(stderr, "Error while querying database: {}", e.what());
    }
    
    return products;
}

std::string Product::toString() const {
    return std::format(
        "{} | {} | {} | {}",
        id, description, unity, price
    );
}

void Products::Functions(){
    Useful useful;
    std::string strOp = "";

    while(true){
        try {
            std::print("{:=^40}\n", " PRODUCT DATABASE ");
            useful.MasterDataMenu();
            std::print("Select an option: ");
            std::getline(std::cin, strOp);
            op = std::stoi(strOp);
        } catch(const std::exception& e) {
            std::cerr << "Error: " << e.what() << '\n';
            continue;
        }

        if(op == 1) {
            Register();
            continue;
        } else if(op == 2) {
            Change();
            continue;
        } else if(op == 3) {
            Delete();
            continue;
        } else if(op == 4) {
            Select();
            continue;
        } else if(op == 5) {
            ListRecords();
            continue;
        } else if(op == 6) {
            Export();
            continue;
        } else if(op == 7) {
            break;
        } else {
            std::println("Invalid option, please select a number between 1 and 7.");
            continue;
        }
    }
}

void Products::Register() {
    Product ctm;
    Useful uf;
    ctm.description = uf.StringField("Description", 50);
    ctm.unity = uf.StringField("Unity", 50);
    ctm.price = uf.FloatField("Price");

    try {
        db << "Insert Into products (description, unity, price) Values (?, ?, ?);"
        << ctm.description << ctm.unity << ctm.price;

        std::println("{0}\nRecord successfully added!\n{0}", std::string(40, '-'));
    } catch(const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
    };
}

void Products::Change() {
    std::vector<Product> productList;
    Product ctm;
    Useful uf;
    int id = 0;

    while(true) {
        id = uf.IntField("Code [0 to list]");
        productList = ListRecords(id);
        if(id != 0) break;
    }

    if(!productList.empty()) {
        try {
            ctm.description = uf.StringField("Description", 50, true, productList[0].description);
            ctm.unity = uf.StringField("Unity", 50, true, productList[0].unity);
            ctm.price = uf.FloatField("Price");

            db << "Update products Set description = ?, unity = ?, price = ? Where id = ?;"
                << ctm.description << ctm.unity << ctm.price << id;

            std::println("{0}\nRecord successfully changed!\n{0}", std::string(40, '-'));
        } catch(const std::exception& e) {
            std::cerr << "Error: " << e.what() << '\n';
        };
    };
}

void Products::Delete(){
    std::vector<Product> productList;
    std::string strval = "";
    Useful uf;
    int id = 0;
    char resp = 'N';

    while(true) {
        id = uf.IntField("Code [0 to list]");
        productList = ListRecords(id);
        if(id != 0) break;
    }

    if(!productList.empty()) {
        try {
            while(true) {
                std::print("Are you sure you want to delete the above record? [Y/N]: ");
                std::getline(std::cin, strval);
                if(!strval.empty()) {
                    resp = static_cast<char>(std::toupper(static_cast<unsigned char>(strval[0])));
                }
                if(resp == 'Y' || resp == 'N') break;
            };

            if(resp == 'Y') {
                db << "Delete From products Where id = ?;" << id;
                std::println("{0}\nRecord successfully deleted!\n{0}", std::string(40, '-'));
            } else {
                std::println("{0}\nRecord WASN'T deleted!\n{0}", std::string(40, '-'));
            }
        } catch(const std::exception& e) {
            std::cerr << "Error: " << e.what() << '\n';
        };
    };
}

void Products::Select() {
    Useful uf;
    int id = uf.IntField("Code");
    ListRecords(id);
}

void Products::Export(){
    Products products;
    Useful uf;
    uf.ExportTextFile(products, "Product");
}

Products::~Products()
{
}
