#include "Cache.hpp"
#include "Exceptions.hpp"
#include <iostream>
#include <stdexcept>
#include <utility>

Cache::Cache(std::size_t capacity, std::unique_ptr<ReplacementPolicy> policy,
             BackingStore& backingStore)
    : capacity_(capacity), clock_(0), policy_(std::move(policy)),
      backingStore_(backingStore) {
    if (capacity_ == 0) throw InvalidCapacity("Capacity phai lon hon 0.");
    if (!policy_) throw std::invalid_argument("ReplacementPolicy khong duoc rong.");
}

void Cache::insertIntoCache(const std::string& key, const std::string& value) {
    auto existing = entries_.find(key);
    if (existing != entries_.end()) {
        existing->second.setValue(value);
        existing->second.recordAccess(++clock_);
        return;
    }

    if (entries_.size() >= capacity_) {
        const std::string victimKey = policy_->selectVictim(entries_);
        entries_.erase(victimKey);
        statistics_.recordEviction();
        std::cout << "[EVICTION] Loai bo Key: " << victimKey << '\n';
    }

    entries_.emplace(key, CacheEntry(key, value, ++clock_));
}

bool Cache::get(const std::string& key, std::string& value) {
    if (key.empty()) throw InvalidKey("Key khong duoc de trong.");

    auto it = entries_.find(key);
    if (it != entries_.end()) {
        it->second.recordAccess(++clock_);
        value = it->second.getValue();
        statistics_.recordHit();
        std::cout << "[CACHE HIT] ";
        return true;
    }

    statistics_.recordMiss();
    std::cout << "[CACHE MISS] ";
    if (!backingStore_.get(key, value)) {
        std::cout << "Khong tim thay Key trong BackingStore.\n";
        return false;
    }

    insertIntoCache(key, value);
    std::cout << "Da nap du lieu tu BackingStore vao Cache.\n";
    return true;
}

void Cache::put(const std::string& key, const std::string& value) {
    if (key.empty()) throw InvalidKey("Key khong duoc de trong.");
    backingStore_.put(key, value); // Write-through: cap nhat kho du lieu goc.
    insertIntoCache(key, value);
}

bool Cache::remove(const std::string& key) {
    if (key.empty()) throw InvalidKey("Key khong duoc de trong.");
    return entries_.erase(key) > 0; // Chi xoa khoi Cache, khong xoa du lieu goc.
}

void Cache::display() const {
    std::cout << "\n--- CACHE " << entries_.size() << "/" << capacity_
              << " | Policy: " << policy_->getName() << " ---\n";
    if (entries_.empty()) {
        std::cout << "Cache dang rong.\n";
        return;
    }
    for (const auto& item : entries_) {
        const CacheEntry& e = item.second;
        std::cout << "Key: " << e.getKey()
                  << " | Value: " << e.getValue()
                  << " | Frequency: " << e.getFrequency()
                  << " | InsertTime: " << e.getInsertionTime()
                  << " | LastAccess: " << e.getLastAccessTime() << '\n';
    }
}

void Cache::displayStatistics() const { statistics_.display(); }
void Cache::resetStatistics() { statistics_.reset(); }
std::size_t Cache::getSize() const { return entries_.size(); }
std::size_t Cache::getCapacity() const { return capacity_; }
std::string Cache::getPolicyName() const { return policy_->getName(); }
