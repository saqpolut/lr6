#include "db.h"
#include "utils.h"
#include <stdexcept>

Database::Database(const std::string& connectionString) : connection(connectionString){
    if (!connection.is_open()){
        throw std::runtime_error("Не удалось подключиться к базе данных.");
    }
}

void Database::executeSqlFile(const std::string& path){
    pqxx::work tx(connection);
    tx.exec(readTextFile(path));
    tx.commit();
}

pqxx::result Database::executeFile(const std::string& path){
    const std::string sql = readTextFile(path);
    pqxx::work tx(connection);
    pqxx::result result = tx.exec(sql);
    tx.commit();
    return result;
}

//выполнение запроса
pqxx::result Database::executeFile(const std::string& path, const std::vector<std::optional<std::string>>& params){
    const std::string sql = readTextFile(path);
    pqxx::work tx(connection);
    pqxx::params p;
    for (const auto& value : params){
        if (value.has_value()){
            p.append(value.value());
        }else{
            p.append();
        }
    }
    pqxx::result result = tx.exec_params(sql, p);
    tx.commit();
    return result;
}