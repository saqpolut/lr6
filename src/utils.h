#pragma once

#include <optional>
#include <string>
#include <vector>

std::string readTextFile(const std::string& path);
std::string trim(const std::string& value);
std::string readLine(const std::string& prompt);
int readInt(const std::string& prompt, int minValue, int maxValue);
double readDouble(const std::string& prompt, double minValue, double maxValue);
std::string readDate(const std::string& prompt);
std::string readChoice(const std::string& prompt, const std::vector<std::string>& allowed);
std::optional<int> readOptionalInt(const std::string& prompt, int minValue, int maxValue);
std::optional<std::string> readOptionalLine(const std::string& prompt);
void printDivider();
std::string makeConnectionString(const std::string& host, 
                                 const std::string& port,
                                 const std::string& dbName, 
                                 const std::string& user,
                                 const std::string& password);
void printTable(const std::vector<std::string>& headers, const std::vector<std::vector<std::string>>& rows);
