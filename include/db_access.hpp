#ifndef DB_ACCESS_HPP
#define DB_ACCESS_HPP

#include <string>
#include <functional>

class Database
{
private:
    struct sqlite3* db_ = nullptr;
    
public:
    explicit Database(const std::string& path);
    ~Database();
    
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    Database(Database&&) noexcept;
    Database& operator=(Database&&) noexcept;

    void execute(const std::string& sql);
    void query(const std::string& sql, std::function<void(int, std::string, int)> callback);
};

#endif //DB_ASCCESS_HPP