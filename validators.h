#pragma once

#include <string>
#include "ipv4.h"

struct ValidationResult {
    bool valid;
    std::string message;
};

// Базовый интерфейс. Конкретные валидаторы наследуются от него.
class IAddressValidator {
public:
    virtual ~IAddressValidator() = default;
    virtual ValidationResult validate(const std::string& address) const = 0;
    virtual std::string getFormatName() const = 0;

protected:
    static bool parseAddress(const std::string& address,
                             int base,
                             bool requireOctalPrefix,
                             bool requireHexPrefix,
                             IPv4Address& result,
                             std::string& error);
};

class DecimalValidator : public IAddressValidator {
public:
    ValidationResult validate(const std::string& address) const override;
    std::string getFormatName() const override;
};

class OctalValidator : public IAddressValidator {
public:
    ValidationResult validate(const std::string& address) const override;
    std::string getFormatName() const override;
};

class HexadecimalValidator : public IAddressValidator {
public:
    ValidationResult validate(const std::string& address) const override;
    std::string getFormatName() const override;
};
