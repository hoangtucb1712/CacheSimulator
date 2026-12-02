#pragma once
#include <string>
#include <unordered_map>

class BackingStore {
private:
    std::unordered_map<std::string, std::string> data_;

public:
    void put(const std::string& key, const std::string& value);
    bool get(const std::string& key, std::string& value) const;
    bool remove(const std::string& key);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void display() const;
};
