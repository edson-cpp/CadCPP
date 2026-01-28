#include <iostream>
#include "useful.hpp"
#include <print>
#include <limits>
#include <filesystem>

Useful::Useful(/* args */)
{
}

Useful::~Useful()
{
}

void Useful::MainMenu()
{
    std::println("[ 1 ] - Customers");
    std::println("[ 2 ] - Products");
    std::println("[ 3 ] - Accounts");
    std::println("[ 4 ] - Sales");
    std::println("[ 5 ] - Exit");
}

void Useful::MasterDataMenu()
{
    std::println("[ 1 ] - Register");
    std::println("[ 2 ] - Modify");
    std::println("[ 3 ] - Delete");
    std::println("[ 4 ] - Select");
    std::println("[ 5 ] - List");
    std::println("[ 6 ] - Export");
    std::println("[ 7 ] - Return to main menu");
}

/*
    ---> Controls possible typos or incorrect data types entered by user: Format Int
    :param msg: Message to pass on cin - Type(str)
    :return: Returns the value typed by user
*/
int Useful::IntField(std::string msg) {
    int value = 0;
    std::string strval = "";

    while(true) {
        try {
            std::print("{}: ", msg);
            std::getline(std::cin, strval);
            value = std::stoi(strval);
            break;
        } catch(const std::invalid_argument&) {
            std::println("Incorrect data type, please type an integer value.");
        } catch(const std::exception& e) {
            std::cerr << e.what() << '\n';
        };
    };
    return value;
}

/*
    ---> Controls possible typos or incorrect data types entered by user: Format Float
    :param msg: Message to pass on cin - Type(str)
    :return: Returns the value typed by user
*/
float Useful::FloatField(std::string msg) {
    float value = 0;
    std::string strval = "";

    while(true) {
        try {
            std::print("{}: ", msg);
            std::getline(std::cin, strval);
            value = std::stof(strval);
            break;
        } catch(const std::invalid_argument&) {
            std::println("Incorrect data type, please type an float value.");
        } catch(const std::exception& e) {
            std::cerr << e.what() << '\n';
        };
    };
    return value;
}

/*
    ---> Controls possible typos or incorrect data types entered by user: Format String
    :param msg: Message to pass on cin - Type(str)
    :param width: Max field width - Type(int)
    :param change: Define whether to ask customer if the field is going to be changed
    :param field: Provide the name of the field that will be displayed to the customer asking if they want to make a change
    :param value: Value currently in the database
    :return: Returns the value typed by user
*/
std::string Useful::StringField(std::string msg, int width, bool change, std::string value) {
    char changeChr = 'Y';
    std::string strval = "";

    while(true) {
        try {
            if(change) {
                while(true) {
                    std::print("Change field {0}: [Y/N]: ", msg);
                    std::getline(std::cin, strval);
                    if(!strval.empty()) {
                        changeChr = static_cast<char>(std::toupper(static_cast<unsigned char>(strval[0])));
                    }
                    if(changeChr == 'Y' || changeChr == 'N') break;
                }
            };

            if(changeChr == 'Y') {
                if(width == 0) {
                    std::print("{}: ", msg);
                } else {
                    std::print("{0} - Max {1}: ", msg, width);
                };
                std::getline(std::cin, value);
            };

            break;
        } catch(const std::exception& e) {
            std::cerr << e.what() << '\n';
        };
    };
    return value;
}
