#include "BackingStore.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>

void BackingStore::put(const std::string& key, const std::string& value) {
    data_[key] = value;
}

bool BackingStore::get(const std::string& key, std::string& value) const {
    auto it = data_.find(key);
    if (it == data_.end()) return false;
    value = it->second;
    return true;
}

bool BackingStore::remove(const std::string& key) {
    return data_.erase(key) > 0;
}

bool BackingStore::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) return false;
    for (const auto& item : data_)
        out << std::quoted(item.first) << ' ' << std::quoted(item.second) << '\n';
    return true;
}

bool BackingStore::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;
    data_.clear();
    std::string key, value;
    while (in >> std::quoted(key) >> std::quoted(value))
        data_[key] = value;
    return true;
}

void BackingStore::display() const {
    std::cout << "\n--- BACKING STORE ---\n";
    if (data_.empty()) {
        std::cout << "BackingStore dang rong.\n";
        return;
    }
    for (const auto& item : data_)
        std::cout << "Key: " << item.first << " | Value: " << item.second << '\n';
}
