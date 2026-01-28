#include <iostream>
#include "useful.hpp"
#include "customers.hpp"
#include <print>
#include <format>

Customers::Customers() : db("regcpp.db") {
    std::println("Database opened successfully.");
}

std::vector<Customer> Customers::ListRecords(int id, bool print){
    std::vector<Customer> customers;

    try {
        query = "Select id, name, street, numb, zipcode, state, city, district, phone, ssn, email From customers";
        if(id != 0) query += " Where id = ?";

        auto callback = [&](int cid, std::string name, std::string street, std::string numb, std::string zipcode, 
            std::string state, std::string city, std::string district, std::string phone, std::string ssn, std::string email) {
                customers.push_back({cid, name, street, numb, zipcode, state, city, district, phone, ssn, email});
            };

        if(id == 0){
            db << query >> callback;
        } else {
            db << query << id >> callback;
        };

        if (customers.empty()) {
            std::println("{0}\nNo records!\n{0}", std::string(40, '-'));
            return customers;
        }

        if (print) {
            /*std::println("\n{}", std::string(40, '-'));
            for (const auto& c : customers) {
                std::println("{0} | {1} | {2} | {3} | {4} | {5} | {6} | {7} | {8} | {9} | {10}", 
                    c.id, c.name, c.street, c.numb, c.zipcode, c.state, c.city, c.district, c.phone, c.ssn, c.email);
            }
            std::println("{}\n", std::string(40, '-'));*/
        }
    } catch(const std::exception& e) {
        std::println(stderr, "Error while querying database: {}", e.what());
    }
    
    return customers;
}

std::string Customer::toString() const {
    return std::format(
        "{} | {} | {} | {} | {} | {} | {} | {} | {} | {} | {}",
        id, name, street, numb, zipcode, state,
        city, district, phone, ssn, email
    );
}

void Customers::Functions(){
    Useful useful;
    std::string strOp = "";

    while(true){
        try {
            std::print("{:=^40}\n", " CUSTOMER DATABASE ");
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

void Customers::Register() {
    Customer ctm;
    Useful uf;
    ctm.name = uf.StringField("Name", 50);
    ctm.street = uf.StringField("Street name", 50);
    ctm.numb = uf.StringField("Number", 10);
    ctm.zipcode = uf.StringField("Zipcode", 10);
    ctm.state = uf.StringField("State", 50);
    ctm.city = uf.StringField("City", 50);
    ctm.district = uf.StringField("District", 50);
    ctm.phone = uf.StringField("Phone", 14);
    ctm.ssn = uf.StringField("SSN", 18);
    ctm.email = uf.StringField("E-mail", 50);

    try {
        db << "Insert Into customers (name, street, numb, zipcode, state, city, district, phone, ssn, email) "
        "Values (?, ?, ?, ?, ?, ?, ?, ?, ?, ?);"
        << ctm.name << ctm.street << ctm.numb << ctm.zipcode << ctm.state
        << ctm.city << ctm.district << ctm.phone << ctm.ssn << ctm.email;

        std::println("{0}\nRecord successfully added!\n{0}", std::string(40, '-'));
    } catch(const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
    };
}

void Customers::Change() {
    std::vector<Customer> customerList;
    Customer ctm;
    Useful uf;
    int id = 0;

    while(true) {
        id = uf.IntField("Code [0 to list]");
        customerList = ListRecords(id);
        if(id != 0) break;
    }

    if(!customerList.empty()) {
        try {
            ctm.name = uf.StringField("Name", 50, true, customerList[0].name);
            ctm.street = uf.StringField("Street name", 50, true, customerList[0].street);
            ctm.numb = uf.StringField("Number", 10, true, customerList[0].numb);
            ctm.zipcode = uf.StringField("Zipcode", 10, true, customerList[0].zipcode);
            ctm.state = uf.StringField("State", 50, true, customerList[0].state);
            ctm.city = uf.StringField("City", 50, true, customerList[0].city);
            ctm.district = uf.StringField("District", 50, true, customerList[0].district);
            ctm.phone = uf.StringField("Phone", 14, true, customerList[0].phone);
            ctm.ssn = uf.StringField("SSN", 18, true, customerList[0].ssn);
            ctm.email = uf.StringField("E-mail", 50, true, customerList[0].email);

            db << "Update customers Set name = ?, street = ?, numb = ?, zipcode = ?, state = ?,"
                " city = ?, district = ?, phone = ?, ssn = ?, email = ? Where id = ?;"
                << ctm.name << ctm.street << ctm.numb << ctm.zipcode << ctm.state
                << ctm.city << ctm.district << ctm.phone << ctm.ssn << ctm.email << id;

            std::println("{0}\nRecord successfully changed!\n{0}", std::string(40, '-'));
        } catch(const std::exception& e) {
            std::cerr << "Error: " << e.what() << '\n';
        };
    };
}

void Customers::Delete(){
    std::vector<Customer> customerList;
    std::string strval = "";
    Useful uf;
    int id = 0;
    char resp = 'N';

    while(true) {
        id = uf.IntField("Code [0 to list]");
        customerList = ListRecords(id);
        if(id != 0) break;
    }

    if(!customerList.empty()) {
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
                db << "Delete From customers Where id = ?;" << id;
                std::println("{0}\nRecord successfully deleted!\n{0}", std::string(40, '-'));
            } else {
                std::println("{0}\nRecord WASN'T deleted!\n{0}", std::string(40, '-'));
            }
        } catch(const std::exception& e) {
            std::cerr << "Error: " << e.what() << '\n';
        };
    };
}

void Customers::Select() {
    Useful uf;
    int id = uf.IntField("Code");
    ListRecords(id);
}

void Customers::Export(){
    Customers customers;
    Useful uf;
    uf.ExportTextFile(customers, "Customer");
}

Customers::~Customers()
{
}