#pragma once
#include "ReplacementPolicy.hpp"

class FIFO : public ReplacementPolicy {
public:
    std::string getName() const override;
    std::string selectVictim(
        const std::unordered_map<std::string, CacheEntry>& entries) const override;
};
