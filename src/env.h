#pragma once

#include <string>
#include <unordered_map>

class Env {
public:
    explicit Env(const std::string& path);
    std::string get(const std::string& key, const std::string& defaultValue = "") const;
    std::string require(const std::string& key) const;

private:
    std::unordered_map<std::string, std::string> values;
};