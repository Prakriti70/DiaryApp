#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

std::vector<std::string> read_entries();
void save_entries(const std::vector<std::string>& entries);
std::string read_password();
void save_password(const std::string& pass);
std::string get_current_timestamp();

#endif // UTILS_H
