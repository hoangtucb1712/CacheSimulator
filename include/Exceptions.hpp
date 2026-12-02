#pragma once
#include <stdexcept>
#include <string>

class InvalidKey : public std::invalid_argument {
public:
    explicit InvalidKey(const std::string& message)
        : std::invalid_argument(message) {}
};

class InvalidCapacity : public std::invalid_argument {
public:
    explicit InvalidCapacity(const std::string& message)
        : std::invalid_argument(message) {}
};
