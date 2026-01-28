#include <iostream>
#include <format>
#include "useful.hpp"
#include <print>
#include "customers.hpp"
#include "products.hpp"
#include "accounts.hpp"

int main(){
    Useful useful;
    std::string strOp = "";
    int op;

    while (true)
    {
        try
        {
            std::print("{:=^40}\n", " MAIN MENU ");
            useful.MainMenu();
            std::println("Select an option: ");
            std::getline(std::cin, strOp);
            op = std::stoi(strOp);
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
            continue;
        }
        
        if(op == 1){
            Customers customers;
            customers.Functions();
        }
        else if(op == 2){
            Products products;
            products.Functions();
        }
        else if(op == 3){
            Accounts accounts;
            accounts.Functions();
        }
        else if(op == 4){
            std::println("You selected option {}", op);
        }
        else if(op == 5){
            break;
        }
        else{
            std::println("Invalid option, please select one from the menu.");
            continue;
        }
    }
    
}
