#include "validators.h"

#include <array>
#include <cctype>
#include <sstream>
#include <vector>

bool IAddressValidator::parseAddress(const std::string& address,
                                     int base,
                                     bool requireOctalPrefix,
                                     bool requireHexPrefix,
                                     IPv4Address& result,
                                     std::string& error) {
    std::vector<std::string> parts;
    std::stringstream input(address);
    std::string part;

    while (std::getline(input, part, '.')) {
        parts.push_back(part);
    }

    if (parts.size() != 4) {
        error = "IPv4-адрес должен содержать ровно четыре октета.";
        return false;
    }

    std::array<unsigned int, 4> octets{};

    for (std::size_t i = 0; i < parts.size(); ++i) {
        const std::string& token = parts[i];

        if (token.empty()) {
            error = "Обнаружен пустой октет.";
            return false;
        }

        std::size_t pos = 0;

        if (requireHexPrefix) {
            if (token.size() < 3 || token[0] != '0' ||
                (token[1] != 'x' && token[1] != 'X')) {
                error = "Каждый шестнадцатеричный октет должен начинаться с 0x.";
                return false;
            }
            pos = 2;
        } else if (requireOctalPrefix) {
            if (token.size() > 1 && token[0] == '0') {
                pos = 1;
            } else if (token.size() > 1) {
                error = "Многозначный восьмеричный октет должен начинаться с 0.";
                return false;
            }
        }

        if (pos == token.size()) {
            error = "После префикса нет цифр.";
            return false;
        }

        unsigned int value = 0;

        for (; pos < token.size(); ++pos) {
            const unsigned char ch = static_cast<unsigned char>(token[pos]);
            int digit = -1;

            if (ch >= '0' && ch <= '9') {
                digit = ch - '0';
            } else if (ch >= 'a' && ch <= 'f') {
                digit = ch - 'a' + 10;
            } else if (ch >= 'A' && ch <= 'F') {
                digit = ch - 'A' + 10;
            }

            if (digit < 0 || digit >= base) {
                error = "В октете есть недопустимый символ для выбранной системы счисления.";
                return false;
            }

            // Проверка до умножения защищает от переполнения.
            if (value > (255u - static_cast<unsigned int>(digit)) /
                            static_cast<unsigned int>(base)) {
                error = "Значение октета должно находиться в диапазоне от 0 до 255.";
                return false;
            }

            value = value * static_cast<unsigned int>(base) +
                    static_cast<unsigned int>(digit);
        }

        octets[i] = value;
    }

    result = IPv4Address(octets);
    return true;
}

ValidationResult DecimalValidator::validate(const std::string& address) const {
    IPv4Address parsed({0, 0, 0, 0});
    std::string error;
    const bool ok = parseAddress(address, 10, false, false, parsed, error);
    return {ok, ok ? "Корректный десятичный IPv4-адрес." : error};
}

std::string DecimalValidator::getFormatName() const {
    return "Десятичный";
}

ValidationResult OctalValidator::validate(const std::string& address) const {
    IPv4Address parsed({0, 0, 0, 0});
    std::string error;
    const bool ok = parseAddress(address, 8, true, false, parsed, error);
    return {ok, ok ? "Корректный восьмеричный IPv4-адрес." : error};
}

std::string OctalValidator::getFormatName() const {
    return "Восьмеричный";
}

ValidationResult HexadecimalValidator::validate(const std::string& address) const {
    IPv4Address parsed({0, 0, 0, 0});
    std::string error;
    const bool ok = parseAddress(address, 16, false, true, parsed, error);
    return {ok, ok ? "Корректный шестнадцатеричный IPv4-адрес." : error};
}

std::string HexadecimalValidator::getFormatName() const {
    return "Шестнадцатеричный";
}
