#include "FIFO.hpp"
#include <stdexcept>

std::string FIFO::getName() const { return "FIFO"; }

std::string FIFO::selectVictim(
    const std::unordered_map<std::string, CacheEntry>& entries) const {
    if (entries.empty()) throw std::runtime_error("Cache rong, khong co phan tu de thay the.");
    auto victim = entries.begin();
    for (auto it = entries.begin(); it != entries.end(); ++it)
        if (it->second.getInsertionTime() < victim->second.getInsertionTime())
            victim = it;
    return victim->first;
}
