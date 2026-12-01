#include "ipv4.h"

#include <sstream>

IPv4Address::IPv4Address(const std::array<unsigned int, 4>& octets)
    : octets_(octets) {
}

const std::array<unsigned int, 4>& IPv4Address::getOctets() const {
    return octets_;
}

std::string IPv4Address::toDecimalString() const {
    std::ostringstream out;
    for (std::size_t i = 0; i < octets_.size(); ++i) {
        if (i != 0) {
            out << '.';
        }
        out << octets_[i];
    }
    return out.str();
}
