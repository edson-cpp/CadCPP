#include <iostream>
#include "useful.hpp"
#include "accounts.hpp"
#include <print>
#include <format>

Accounts::Accounts() : db("regcpp.db") {
    std::println("Database opened successfully.");
}

std::vector<Account> Accounts::ListRecords(int id, bool print){
    std::vector<Account> accounts;

    try {
        query = "Select id, description, agency, numb From accounts";
        if(id != 0) query += " Where id = ?";

        auto callback = [&](int cid, std::string description, std::string agency, std::string numb) {
                accounts.push_back({cid, description, agency, numb});
            };

        if(id == 0){
            db << query >> callback;
        } else {
            db << query << id >> callback;
        };

        if (accounts.empty()) {
            std::println("{0}\nNo records!\n{0}", std::string(40, '-'));
            return accounts;
        }

        if (print) {
            std::println("\n{}", std::string(40, '-'));
            for (const auto& c : accounts) {
                std::println("{0} | {1} | {2} | {3}", 
                    c.id, c.description, c.agency, c.numb);
            }
            std::println("{}\n", std::string(40, '-'));
        }
    } catch(const std::exception& e) {
        std::println(stderr, "Error while querying database: {}", e.what());
    }
    
    return accounts;
}

std::string Account::toString() const {
    return std::format("{} | {} | {} | {}", id, description, agency, numb);
}

void Accounts::Functions(){
    Useful useful;
    std::string strOp = "";

    while(true){
        try {
            std::print("{:=^40}\n", " ACCOUNT DATABASE ");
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

void Accounts::Register() {
    Account ctm;
    Useful uf;
    ctm.description = uf.StringField("Description", 50);
    ctm.agency = uf.StringField("Agency", 50);
    ctm.numb = uf.StringField("Number", 10);

    try {
        db << "Insert Into accounts (description, agency, numb) Values (?, ?, ?);"
        << ctm.description << ctm.agency << ctm.numb;

        std::println("{0}\nRecord successfully added!\n{0}", std::string(40, '-'));
    } catch(const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
    };
}

void Accounts::Change() {
    std::vector<Account> accountList;
    Account ctm;
    Useful uf;
    int id = 0;

    while(true) {
        id = uf.IntField("Code [0 to list]");
        accountList = ListRecords(id);
        if(id != 0) break;
    }

    if(!accountList.empty()) {
        try {
            ctm.description = uf.StringField("Description", 50, true, accountList[0].description);
            ctm.agency = uf.StringField("Agency", 50, true, accountList[0].agency);
            ctm.numb = uf.StringField("Number", 10, true, accountList[0].numb);

            db << "Update accounts Set description = ?, agency = ?, numb = ? Where id = ?;"
                << ctm.description << ctm.agency << ctm.numb << id;

            std::println("{0}\nRecord successfully changed!\n{0}", std::string(40, '-'));
        } catch(const std::exception& e) {
            std::cerr << "Error: " << e.what() << '\n';
        };
    };
}

void Accounts::Delete(){
    std::vector<Account> accountList;
    std::string strval = "";
    Useful uf;
    int id = 0;
    char resp = 'N';

    while(true) {
        id = uf.IntField("Code [0 to list]");
        accountList = ListRecords(id);
        if(id != 0) break;
    }

    if(!accountList.empty()) {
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
                db << "Delete From accounts Where id = ?;" << id;
                std::println("{0}\nRecord successfully deleted!\n{0}", std::string(40, '-'));
            } else {
                std::println("{0}\nRecord WASN'T deleted!\n{0}", std::string(40, '-'));
            }
        } catch(const std::exception& e) {
            std::cerr << "Error: " << e.what() << '\n';
        };
    };
}

void Accounts::Select() {
    Useful uf;
    int id = uf.IntField("Code");
    ListRecords(id);
}

void Accounts::Export(){
    Accounts accounts;
    Useful uf;
    uf.ExportTextFile(accounts, "Account");
}

Accounts::~Accounts()
{
}