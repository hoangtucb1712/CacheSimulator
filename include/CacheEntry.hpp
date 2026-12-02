#pragma once
#include <string>

class CacheEntry {
private:
    std::string key_;
    std::string value_;
    unsigned int frequency_;
    unsigned long long insertionTime_;
    unsigned long long lastAccessTime_;

public:
    CacheEntry(const std::string& key, const std::string& value,
               unsigned long long time);

    const std::string& getKey() const;
    const std::string& getValue() const;
    unsigned int getFrequency() const;
    unsigned long long getInsertionTime() const;
    unsigned long long getLastAccessTime() const;

    void setValue(const std::string& value);
    void recordAccess(unsigned long long time);
};
