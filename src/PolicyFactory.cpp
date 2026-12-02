#include "PolicyFactory.hpp"
#include "LRU.hpp"
#include "LFU.hpp"
#include "FIFO.hpp"
#include <algorithm>
#include <cctype>
#include <stdexcept>

std::unique_ptr<ReplacementPolicy> PolicyFactory::createPolicy(const std::string& name) {
    std::string normalized = name;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });

    if (normalized == "LRU") return std::make_unique<LRU>();
    if (normalized == "LFU") return std::make_unique<LFU>();
    if (normalized == "FIFO") return std::make_unique<FIFO>();
    throw std::invalid_argument("Policy khong hop le. Hay chon LRU, LFU hoac FIFO.");
}
