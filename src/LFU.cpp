#include "LFU.hpp"
#include <stdexcept>

std::string LFU::getName() const { return "LFU"; }

std::string LFU::selectVictim(
    const std::unordered_map<std::string, CacheEntry>& entries) const {
    if (entries.empty()) throw std::runtime_error("Cache rong, khong co phan tu de thay the.");
    auto victim = entries.begin();
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        const auto& a = it->second;
        const auto& b = victim->second;
        if (a.getFrequency() < b.getFrequency() ||
            (a.getFrequency() == b.getFrequency() &&
             a.getLastAccessTime() < b.getLastAccessTime()))
            victim = it;
    }
    return victim->first;
}
