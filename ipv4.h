#pragma once

#include <array>
#include <string>

class IPv4Address {
public:
    explicit IPv4Address(const std::array<unsigned int, 4>& octets);

    const std::array<unsigned int, 4>& getOctets() const;
    std::string toDecimalString() const;

private:
    std::array<unsigned int, 4> octets_;
};
