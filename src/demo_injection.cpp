#include "db.h"
#include "env.h"
#include "utils.h"

#include <iostream>
#include <pqxx/pqxx>
#include <string>

int main() {
    try {
        Env env(".env");
        std::string connStr = makeConnectionString(
            env.require("DB_HOST"),
            env.require("DB_PORT"),
            env.require("DB_NAME"),
            env.require("DB_USER"),
            env.require("DB_PASSWORD")
        );

        pqxx::connection conn(connStr);
        std::string userInput = readLine("Введите название (УЯЗВИМЫЙ ПОИСК): ");

        pqxx::work tx(conn);
        // Специально уязвимая конкатенация строк для демонстрации SQL-инъекции
        std::string sql = "SELECT id, title, release_year FROM games WHERE title ILIKE '%" + userInput + "%';";
        
        std::cout << "\nВыполняемый SQL:\n" << sql << "\n\n";
        pqxx::result res = tx.exec(sql);
        tx.commit();

        std::vector<std::vector<std::string>> rows;
        for (const auto& row : res) {
            rows.push_back({row[0].c_str(), row[1].c_str(), row[2].c_str()});
        }
        printTable({"id", "title", "release_year"}, rows);

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
        return 1;
    }
    return 0;
}