#pragma once

#include <pqxx/pqxx>
#include <optional>
#include <string>
#include <vector>

class Database{
public:
    explicit Database(const std::string& connectionString);
    void executeSqlFile(const std::string& path);
    pqxx::result executeFile(const std::string& path);
    pqxx::result executeFile(const std::string& path, const std::vector<std::optional<std::string>>& params);

private:
    pqxx::connection connection;
};