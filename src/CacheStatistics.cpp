#include "CacheStatistics.hpp"
#include <iomanip>
#include <iostream>

void CacheStatistics::recordHit() { ++hits_; }
void CacheStatistics::recordMiss() { ++misses_; }
void CacheStatistics::recordEviction() { ++evictions_; }
void CacheStatistics::reset() { hits_ = misses_ = evictions_ = 0; }
std::size_t CacheStatistics::getHits() const { return hits_; }
std::size_t CacheStatistics::getMisses() const { return misses_; }
std::size_t CacheStatistics::getEvictions() const { return evictions_; }

double CacheStatistics::getHitRate() const {
    const std::size_t total = hits_ + misses_;
    return total == 0 ? 0.0 : 100.0 * static_cast<double>(hits_) / total;
}

void CacheStatistics::display() const {
    std::cout << "\n--- THONG KE ---\n"
              << "Cache Hit : " << hits_ << '\n'
              << "Cache Miss: " << misses_ << '\n'
              << "Eviction  : " << evictions_ << '\n'
              << "Hit Rate  : " << std::fixed << std::setprecision(2)
              << getHitRate() << "%\n";
}
