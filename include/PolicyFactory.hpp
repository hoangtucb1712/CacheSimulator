#pragma once
#include "ReplacementPolicy.hpp"
#include <memory>
#include <string>

class PolicyFactory {
public:
    static std::unique_ptr<ReplacementPolicy> createPolicy(const std::string& name);
};
