#pragma once
#include "BackingStore.hpp"
#include "CacheEntry.hpp"
#include "CacheStatistics.hpp"
#include "ReplacementPolicy.hpp"
#include <memory>
#include <string>
#include <unordered_map>

class Cache {
private:
    std::size_t capacity_;
    unsigned long long clock_;
    std::unordered_map<std::string, CacheEntry> entries_;
    std::unique_ptr<ReplacementPolicy> policy_;
    BackingStore& backingStore_;
    CacheStatistics statistics_;

    void insertIntoCache(const std::string& key, const std::string& value);

public:
    Cache(std::size_t capacity, std::unique_ptr<ReplacementPolicy> policy,
          BackingStore& backingStore);

    bool get(const std::string& key, std::string& value);
    void put(const std::string& key, const std::string& value);
    bool remove(const std::string& key);
    void display() const;
    void displayStatistics() const;
    void resetStatistics();
    std::size_t getSize() const;
    std::size_t getCapacity() const;
    std::string getPolicyName() const;
};
