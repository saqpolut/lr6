#include "db.h"
#include "env.h"
#include "utils.h"

#include <ctime>
#include <filesystem>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {
std::string resolvePath(const std::string& relative) {
    const std::vector<std::string> candidates = {
        relative,
        "../" + relative,
        "../../" + relative
    };
    for (const auto& candidate : candidates) {
        if (fs::exists(candidate)) {
            return candidate;
        }
    }
    return relative;
}

int maxAllowedYear() {
    const std::time_t now = std::time(nullptr);
    const std::tm* local = std::localtime(&now);
    if (local == nullptr) {
        throw std::runtime_error("Не удалось определить текущий год.");
    }
    return local->tm_year + 1901;
}

void printResult(const pqxx::result& result) {
    std::vector<std::string> headers;
    headers.reserve(static_cast<size_t>(result.columns()));
    for (pqxx::row::size_type i = 0; i < result.columns(); ++i) {
        headers.emplace_back(result.column_name(i));
    }

    std::vector<std::vector<std::string>> rows;
    rows.reserve(result.size());
    for (const auto& row : result) {
        std::vector<std::string> values;
        values.reserve(static_cast<size_t>(row.size()));
        for (const auto& field : row) {
            if (field.is_null()) {
                values.emplace_back("NULL");
            } else {
                values.emplace_back(field.c_str());
            }
        }
        rows.push_back(values);
    }

    printTable(headers, rows);
    std::cout << "Строк: " << result.size() << "\n";
}

void showMenu() {
    printDivider();
    std::cout << "Каталог видеоигр и личная коллекция\n";
    std::cout << "1.  Показать каталог игр (JOIN)\n";
    std::cout << "2.  Найти игру по названию\n";
    std::cout << "3.  Фильтр игр по жанру\n";
    std::cout << "4.  Фильтр игр по платформе\n";
    std::cout << "5.  Показать личную коллекцию\n";
    std::cout << "6.  Добавить игру в коллекцию\n";
    std::cout << "7.  Изменить прогресс и оценку в коллекции\n";
    std::cout << "8.  Обновить данные об игре\n";
    std::cout << "9.  Удалить запись из коллекции\n";
    std::cout << "10. Подсчитать игры по жанрам\n";
    std::cout << "11. Найти повторяющиеся названия игр\n";
    std::cout << "12. Показать справочники (компании/платформы/жанры)\n";
    std::cout << "0.  Выход\n";
}

void showReferences(Database& db) {
    std::cout << "\nКомпании:\n";
    printResult(db.executeFile(resolvePath("sql/queries/reference_companies.sql")));
    std::cout << "\nПлатформы:\n";
    printResult(db.executeFile(resolvePath("sql/queries/reference_platforms.sql")));
    std::cout << "\nЖанры:\n";
    printResult(db.executeFile(resolvePath("sql/queries/reference_genres.sql")));
}

void showGenres(Database& db) {
    std::cout << "\nЖанры:\n";
    printResult(db.executeFile(resolvePath("sql/queries/reference_genres.sql")));
}

void showPlatforms(Database& db) {
    std::cout << "\nПлатформы:\n";
    printResult(db.executeFile(resolvePath("sql/queries/reference_platforms.sql")));
}

void showGames(Database& db) {
    std::cout << "\nИгры в каталоге:\n";
    printResult(db.executeFile(resolvePath("sql/queries/reference_games.sql")));
}

void showCollection(Database& db) {
    std::cout << "\nЗаписи коллекции:\n";
    printResult(db.executeFile(resolvePath("sql/queries/reference_collection.sql")));
}

} 

int main() {
    try {
        const std::string envPath = resolvePath(".env");
        Env env(envPath);
        std::string connectionString = makeConnectionString(
            env.require("DB_HOST"),
            env.require("DB_PORT"),
            env.require("DB_NAME"),
            env.require("DB_USER"),
            env.require("DB_PASSWORD")
        );

        Database db(connectionString);
        std::cout << "Подключение к PostgreSQL выполнено успешно.\n";
        std::cout << "При первом запуске выполните SQL-скрипты sql/schema.sql и sql/seed.sql.\n";

        while (true) {
            showMenu();
            std::string choice = readLine("Выберите пункт меню: ");

            if (choice == "0") {
                std::cout << "Выход.\n";
                break;
            } else if (choice == "1") {
                printResult(db.executeFile(resolvePath("sql/queries/01_catalog_join.sql")));
            } else if (choice == "2") {
                std::string pattern = readLine("Введите часть названия: ");
                printResult(db.executeFile(resolvePath("sql/queries/02_search_by_title.sql"), {std::optional<std::string>(pattern)}));
            } else if (choice == "3") {
                showGenres(db);
                std::string genre = readLine("Введите жанр: ");
                printResult(db.executeFile(resolvePath("sql/queries/03_filter_by_genre.sql"), {std::optional<std::string>(genre)}));
            } else if (choice == "4") {
                showPlatforms(db);
                std::string platform = readLine("Введите платформу: ");
                printResult(db.executeFile(resolvePath("sql/queries/04_filter_by_platform.sql"), {std::optional<std::string>(platform)}));
            } else if (choice == "5") {
                printResult(db.executeFile(resolvePath("sql/queries/05_collection_view.sql")));
            } else if (choice == "6") {
                showGames(db);
                int gameId = readInt("ID игры: ", 1, 1000000);
                std::string addedDate = readDate("Дата добавления (YYYY-MM-DD): ");
                double price = readDouble("Цена: ", 0.0, 1000000.0);
                std::string format = readChoice("Формат (Цифровая/Диск/Картридж/Бесплатная): ",
                                                {"Цифровая", "Диск", "Картридж", "Бесплатная"});
                std::string progress = readChoice("Прогресс (Не начата/Играю/Пройдена/Брошена): ",
                                                  {"Не начата", "Играю", "Пройдена", "Брошена"});
                std::optional<int> score = readOptionalInt("Оценка 1-10 (пусто, если нет): ", 1, 10);
                std::optional<std::string> note = readOptionalLine("Примечание (можно пусто): ");

                std::vector<std::optional<std::string>> params;
                params.emplace_back(std::to_string(gameId));
                params.emplace_back(addedDate);
                params.emplace_back(std::to_string(price));
                params.emplace_back(format);
                params.emplace_back(progress);
                if (score.has_value()) {
                    params.emplace_back(std::to_string(*score));
                } else {
                    params.emplace_back(std::nullopt);
                }
                if (note.has_value()) {
                    params.emplace_back(*note);
                } else {
                    params.emplace_back(std::nullopt);
                }

                pqxx::result result = db.executeFile(resolvePath("sql/queries/06_add_to_collection.sql"), params);
                std::cout << "Игра добавлена в коллекцию.\n";
                printResult(result);
            } else if (choice == "7") {
                showCollection(db);
                int collectionId = readInt("ID записи коллекции: ", 1, 1000000);
                std::string progress = readChoice("Новый прогресс (Не начата/Играю/Пройдена/Брошена): ",
                                                  {"Не начата", "Играю", "Пройдена", "Брошена"});
                std::optional<int> score = readOptionalInt("Новая оценка 1-10 (пусто, если нет): ", 1, 10);
                std::vector<std::optional<std::string>> params;
                params.emplace_back(std::to_string(collectionId));
                params.emplace_back(progress);
                if (score.has_value()) {
                    params.emplace_back(std::to_string(*score));
                } else {
                    params.emplace_back(std::nullopt);
                }
                pqxx::result result = db.executeFile(resolvePath("sql/queries/07_update_progress_score.sql"), params);
                if (result.empty()) {
                    std::cout << "Запись с таким ID не найдена.\n";
                } else {
                    std::cout << "Запись коллекции обновлена.\n";
                    printResult(result);
                }
            } else if (choice == "8") {
                showGames(db);
                showReferences(db);
                int gameId = readInt("ID игры для обновления: ", 1, 1000000);
                std::string title = readLine("Новое название: ");
                int year = readInt("Новый год выпуска: ", 1970, maxAllowedYear());
                int companyId = readInt("ID компании: ", 1, 1000000);
                int platformId = readInt("ID платформы: ", 1, 1000000);
                int genreId = readInt("ID жанра: ", 1, 1000000);

                pqxx::result result = db.executeFile(
                    resolvePath("sql/queries/08_update_game.sql"),
                    {std::optional<std::string>(std::to_string(gameId)),
                     std::optional<std::string>(title),
                     std::optional<std::string>(std::to_string(year)),
                     std::optional<std::string>(std::to_string(companyId)),
                     std::optional<std::string>(std::to_string(platformId)),
                     std::optional<std::string>(std::to_string(genreId))});
                if (result.empty()) {
                    std::cout << "Игра с таким ID не найдена.\n";
                } else {
                    std::cout << "Данные игры обновлены.\n";
                    printResult(result);
                }
            } else if (choice == "9") {
                showCollection(db);
                int collectionId = readInt("ID записи коллекции для удаления: ", 1, 1000000);
                pqxx::result result = db.executeFile(resolvePath("sql/queries/09_delete_from_collection.sql"),
                                                     {std::optional<std::string>(std::to_string(collectionId))});
                if (result.empty()) {
                    std::cout << "Запись с таким ID не найдена.\n";
                } else {
                    std::cout << "Запись удалена из коллекции.\n";
                    printResult(result);
                }
            } else if (choice == "10") {
                printResult(db.executeFile(resolvePath("sql/queries/10_count_games_by_genre.sql")));
            } else if (choice == "11") {
                printResult(db.executeFile(resolvePath("sql/queries/11_find_duplicate_titles.sql")));
            } else if (choice == "12") {
                showReferences(db);
            } else {
                std::cout << "Неизвестный пункт меню.\n";
            }
        }
    } catch (const pqxx::sql_error& e) {
        std::cerr << "Ошибка SQL: " << e.what() << "\n";
        std::cerr << "Запрос: " << e.query() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
