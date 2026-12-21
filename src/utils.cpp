#include "utils.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
std::size_t utf8Length(const std::string& value){
    std::size_t length = 0;
    for (unsigned char ch : value){
        if ((ch & 0xC0) != 0x80){
            ++length;
        }
    }
    return length;
}

std::string utf8Truncate(const std::string& value, std::size_t limit){
    if (utf8Length(value) <= limit){
        return value;
    }
    std::string result;
    std::size_t length = 0;
    for (unsigned char ch : value){
        if (length >= limit){
            break;
        }
        result.push_back(static_cast<char>(ch));
        if ((ch & 0xC0) != 0x80){
            ++length;
        }
    }
    return result;
}
}

std::string readTextFile(const std::string& path){
    std::ifstream file(path);
    if (!file.is_open()){
        throw std::runtime_error("Не удалось открыть файл: " + path);
    }
    std::ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string trim(const std::string& value){
    const std::string spaces = " \t\r\n";
    const size_t start = value.find_first_not_of(spaces);
    if (start == std::string::npos){
        return "";
    }
    const size_t end = value.find_last_not_of(spaces);
    return value.substr(start, end - start + 1);
}

std::string readLine(const std::string& prompt){
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    if (!std::cin.good() && input.empty()){
        throw std::runtime_error("Ввод завершён.");
    }
    return trim(input);
}

int readInt(const std::string& prompt, int minValue, int maxValue){
    while (true){
        std::string input = readLine(prompt);
        try{
            size_t pos = 0;
            int value = std::stoi(input, &pos);
            if (pos != input.size() || value < minValue || value > maxValue){
                throw std::out_of_range("range");
            }
            return value;
        }catch (...){
            std::cout << "Введите целое число от " << minValue << " до " << maxValue << ".\n";
        }
    }
}

double readDouble(const std::string& prompt, double minValue, double maxValue){
    while (true){
        std::string input = readLine(prompt);
        std::replace(input.begin(), input.end(), ',', '.');
        try{
            size_t pos = 0;
            double value = std::stod(input, &pos);
            if (pos != input.size() || value < minValue || value > maxValue){
                throw std::out_of_range("range");
            }
            return value;
        }catch (...){
            std::cout << "Введите число от " << minValue << " до " << maxValue << ".\n";
        }
    }
}

std::string readDate(const std::string& prompt){
    while (true){
        std::string input = readLine(prompt);
        if (input.size() == 10 &&
            std::isdigit(static_cast<unsigned char>(input[0])) &&
            std::isdigit(static_cast<unsigned char>(input[1])) &&
            std::isdigit(static_cast<unsigned char>(input[2])) &&
            std::isdigit(static_cast<unsigned char>(input[3])) &&
            input[4] == '-' &&
            std::isdigit(static_cast<unsigned char>(input[5])) &&
            std::isdigit(static_cast<unsigned char>(input[6])) &&
            input[7] == '-' &&
            std::isdigit(static_cast<unsigned char>(input[8])) &&
            std::isdigit(static_cast<unsigned char>(input[9])))
            {
            int month = std::stoi(input.substr(5, 2));
            int day = std::stoi(input.substr(8, 2));
            if (month >= 1 && month <= 12 && day >= 1 && day <= 31){
                return input;
            }
        }
        std::cout << "Введите дату в формате YYYY-MM-DD.\n";
    }
}

std::string readChoice(const std::string& prompt, const std::vector<std::string>& allowed) {
    while (true){
        std::string input = readLine(prompt);
        for (const auto& value : allowed){
            if (input == value){
                return input;
            }
        }
        std::cout << "Допустимые значения: ";
        for (size_t i = 0; i < allowed.size(); ++i) {
            std::cout << allowed[i];
            if (i + 1 < allowed.size()){
                std::cout << ", ";
            }
        }
        std::cout << ".\n";
    }
}

std::optional<int> readOptionalInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        std::string input = readLine(prompt);
        if (input.empty()){
            return std::nullopt;
        }
        try{
            size_t pos = 0;
            int value = std::stoi(input, &pos);
            if (pos != input.size() || value < minValue || value > maxValue){
                throw std::out_of_range("range");
            }
            return value;
        }catch (...){
            std::cout << "Введите целое число от " << minValue << " до " << maxValue << " или оставьте пустым.\n";
        }
    }
}

std::optional<std::string> readOptionalLine(const std::string& prompt){
    std::string input = readLine(prompt);
    if (input.empty()){
        return std::nullopt;
    }
    return input;
}

void printDivider(){
    std::cout << std::string(100, '-') << '\n';
}

std::string makeConnectionString(const std::string& host, const std::string& port,
                                 const std::string& dbName, const std::string& user,
                                 const std::string& password){
    return "host=" + host +
           " port=" + port +
           " dbname=" + dbName +
           " user=" + user +
           " password=" + password;
}

void printTable(const std::vector<std::string>& headers, const std::vector<std::vector<std::string>>& rows) {
    if (headers.empty()){
        return;
    }

    std::vector<size_t> widths(headers.size(), 0);
    for (size_t i = 0; i < headers.size(); ++i){
        widths[i] = utf8Length(headers[i]);
    }
    for (const auto& row : rows){
        for (size_t i = 0; i < headers.size() && i < row.size(); ++i){
            widths[i] = std::max(widths[i], utf8Length(row[i]));
        }
    }
    for (auto& width : widths){
        width = std::min<size_t>(width, 40);
    }

    auto printRow = [&](const std::vector<std::string>& row){
        std::cout << "| ";
        for (size_t i = 0; i < headers.size(); ++i) {
            std::string cell = i < row.size() ? row[i] : "";
            if (utf8Length(cell) > widths[i]){
                cell = utf8Truncate(cell, widths[i] > 3 ? widths[i] - 3 : widths[i]);
                if (widths[i] > 3){
                    cell += "...";
                }
            }
            size_t padding = widths[i] > utf8Length(cell) ? widths[i] - utf8Length(cell) : 0;
            std::cout << cell << std::string(padding, ' ');
            if (i + 1 < headers.size()){
                std::cout << " | ";
            }
        }
        std::cout << " |\n";
    };

    printRow(headers);
    std::cout << "|-";
    for (size_t i = 0; i < widths.size(); ++i){
        std::cout << std::string(widths[i], '-');
        if (i + 1 < widths.size()) {
            std::cout << "-|-";
        }
    }
    std::cout << "-|\n";

    if (rows.empty()){
        size_t width = std::min<size_t>(98, widths[0]);
        std::cout << "| " << "(нет данных)" << std::string(width > 12 ? width - 12 : 0, ' ') << " |\n";
        return;
    }

    for (const auto& row : rows){
        printRow(row);
    }
}