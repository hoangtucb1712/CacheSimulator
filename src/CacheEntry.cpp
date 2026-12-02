#include "CacheEntry.hpp"

CacheEntry::CacheEntry(const std::string& key, const std::string& value,
                       unsigned long long time)
    : key_(key), value_(value), frequency_(0),
      insertionTime_(time), lastAccessTime_(time) {}

const std::string& CacheEntry::getKey() const { return key_; }
const std::string& CacheEntry::getValue() const { return value_; }
unsigned int CacheEntry::getFrequency() const { return frequency_; }
unsigned long long CacheEntry::getInsertionTime() const { return insertionTime_; }
unsigned long long CacheEntry::getLastAccessTime() const { return lastAccessTime_; }

void CacheEntry::setValue(const std::string& value) { value_ = value; }

void CacheEntry::recordAccess(unsigned long long time) {
    ++frequency_;
    lastAccessTime_ = time;
}
