#include "Utils.h"
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>

const std::string DIARY_FILE = "diary.txt";
const std::string PASSWORD_FILE = "password.txt";

std::vector<std::string> read_entries() {
    std::vector<std::string> entries;
    std::ifstream file(DIARY_FILE);
    std::string line;
    while (std::getline(file, line))
        if (!line.empty()) entries.push_back(line);
    return entries;
}

void save_entries(const std::vector<std::string>& entries) {
    std::ofstream file(DIARY_FILE, std::ios::trunc);
    for (auto& entry : entries)
        file << entry << "\n";
}

std::string read_password() {
    std::ifstream file(PASSWORD_FILE);
    std::string pass;
    if (file) std::getline(file, pass);
    return pass.empty() ? "1234" : pass;
}

void save_password(const std::string& pass) {
    std::ofstream file(PASSWORD_FILE, std::ios::trunc);
    file << pass;
}

std::string get_current_timestamp() {
    std::time_t now = std::time(nullptr);
    std::tm tm = *std::localtime(&now);
    std::ostringstream oss;
    oss << std::put_time(&tm, "[%Y-%m-%d %H:%M:%S]");
    return oss.str();
}
