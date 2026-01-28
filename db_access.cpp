#include "db_access.hpp"
#include <sqlite3.h>
#include <stdexcept>
#include <iostream>

Database::Database(const std::string& path){
    if (sqlite3_open(path.c_str(), &db_) != SQLITE_OK){
        throw std::runtime_error("Failed to open database: " + std::string(sqlite3_errmsg(db_)));
    }
}

Database::~Database(){
    if (db_) {
        sqlite3_close(db_);
    }
}

Database::Database(Database&& other) noexcept : db_(other.db_) {
    other.db_ = nullptr;
}

Database& Database::operator=(Database&& other) noexcept {
    if (this != &other) {
        if (db_) sqlite3_close(db_);
        db_ = other.db_;
        other.db_ = nullptr;
    }
    return *this;
}

void Database::execute(const std::string& sql) {
    char* errMsg = nullptr;
    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::string msg = errMsg ? errMsg : "Unknown SQL error";
        sqlite3_free(errMsg);
        throw std::runtime_error("SQL error: " + msg);
    }
}

void Database::query(const std::string& sql, std::function<void(int, std::string, int)> callback) {
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK){
        throw std::runtime_error("Failed to prepare query: " + std::string(sqlite3_errmsg(db_)));
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const unsigned char* name = sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        callback(id, reinterpret_cast<const char*>(name), age);
    }

    sqlite3_finalize(stmt);
}

/*Db_access::Connect(){
    import pyodbc

    server = 'localhost\DEV'
    database = 'cadNX'
    username = 'UNX'
    password = '1234'
    try:
        conn = pyodbc.connect('DRIVER={SQL Server};SERVER=' + server +
                              ';DATABASE=' + database + ';UID=' + username + ';PWD=' + password)
        return conn
    except Exception as erro:
        print('Ocorreu um erro na conexão com a base de dados.')
        return False
*/
/*conn = conectar()
cursor = conn.cursor()
ret = cursor.execute(f"Select id, nome, rua, num, cep, estado,"
                         f" cidade, bairro, fone, cpf, email From clientes Where id = 1")
row = cursor.fetchone()
if row:
    print('>0')
else:
    print('0')
while row:
    print(row[0])
    row = cursor.fetchone()
conn.close()
}*/

/*def conectar():
    import pyodbc

    server = 'localhost\DEV'
    database = 'cadNX'
    username = 'UNX'
    password = '1234'
    try:
        conn = pyodbc.connect('DRIVER={SQL Server};SERVER=' + server +
                              ';DATABASE=' + database + ';UID=' + username + ';PWD=' + password)
        return conn
    except Exception as erro:
        print('Ocorreu um erro na conexão com a base de dados.')
        return False

'''conn = conectar()
cursor = conn.cursor()
ret = cursor.execute(f"Select id, nome, rua, num, cep, estado,"
                         f" cidade, bairro, fone, cpf, email From clientes Where id = 1")
row = cursor.fetchone()
if row:
    print('>0')
else:
    print('0')
while row:
    print(row[0])
    row = cursor.fetchone()
conn.close()'''
*/