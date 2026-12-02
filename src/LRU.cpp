#include "LRU.hpp"
#include <stdexcept>

std::string LRU::getName() const { return "LRU"; }

std::string LRU::selectVictim(
    const std::unordered_map<std::string, CacheEntry>& entries) const {
    if (entries.empty()) throw std::runtime_error("Cache rong, khong co phan tu de thay the.");
    auto victim = entries.begin();
    for (auto it = entries.begin(); it != entries.end(); ++it)
        if (it->second.getLastAccessTime() < victim->second.getLastAccessTime())
            victim = it;
    return victim->first;
}
