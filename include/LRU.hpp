#pragma once
#include "ReplacementPolicy.hpp"

class LRU : public ReplacementPolicy {
public:
    std::string getName() const override;
    std::string selectVictim(
        const std::unordered_map<std::string, CacheEntry>& entries) const override;
};
