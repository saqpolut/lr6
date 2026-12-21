#include "env.h"

#include <fstream>
#include <stdexcept>

namespace {
std::string trim(const std::string& value){
    const std::string spaces = " \t\r\n";
    const size_t start = value.find_first_not_of(spaces);
    if (start == std::string::npos){
        return "";
    }
    const size_t end = value.find_last_not_of(spaces);
    return value.substr(start, end - start + 1);
}

static std::string stripQuotes(const std::string& value) {
    if (value.size() >= 2) {
        char first = value.front();
        char last = value.back();
        if ((first == '"' && last == '"') || (first == '\'' && last == '\'')) {
            return value.substr(1, value.size() - 2);
        }
    }
    return value;
}
}

Env::Env(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл окружения: " + path);
    }

    std::string line;
    while (std::getline(file, line)) {
        std::string clean = trim(line);
        if (clean.empty() || clean[0] == '#') {
            continue;
        }
        const size_t pos = clean.find('=');
        if (pos == std::string::npos) {
            continue;
        }
        std::string key = trim(clean.substr(0, pos));
        std::string value = stripQuotes(trim(clean.substr(pos + 1)));
        if (!key.empty()) {
            values[key] = value;
        }
    }
}

std::string Env::get(const std::string& key, const std::string& defaultValue) const{
    auto it = values.find(key);
    if (it == values.end()){
        return defaultValue;
    }
    return it->second;
}

std::string Env::require(const std::string& key) const{
    auto it = values.find(key);
    if (it == values.end() || it->second.empty()){
        throw std::runtime_error("В .env отсутствует обязательный параметр: " + key);
    }
    return it->second;
}