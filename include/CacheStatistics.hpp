#pragma once
#include <cstddef>

class CacheStatistics {
private:
    std::size_t hits_ = 0;
    std::size_t misses_ = 0;
    std::size_t evictions_ = 0;

public:
    void recordHit();
    void recordMiss();
    void recordEviction();
    void reset();
    std::size_t getHits() const;
    std::size_t getMisses() const;
    std::size_t getEvictions() const;
    double getHitRate() const;
    void display() const;
};
