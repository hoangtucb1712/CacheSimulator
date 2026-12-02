#pragma once
#include "CacheEntry.hpp"
#include <string>
#include <unordered_map>

class ReplacementPolicy {
public:
    virtual ~ReplacementPolicy() = default;
    virtual std::string getName() const = 0;
    virtual std::string selectVictim(
        const std::unordered_map<std::string, CacheEntry>& entries) const = 0;
};
