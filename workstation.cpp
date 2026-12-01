#include "workstation.h"

#include <iostream>

SysAdminWorkstation::SysAdminWorkstation() {
    validators_.push_back(std::make_unique<DecimalValidator>());
    validators_.push_back(std::make_unique<OctalValidator>());
    validators_.push_back(std::make_unique<HexadecimalValidator>());
}

void SysAdminWorkstation::checkAddress(std::size_t validatorIndex,
                                       const std::string& address) {
    if (validatorIndex >= validators_.size()) {
        std::cout << "Ошибка: неизвестный формат адреса.\n";
        return;
    }

    // Вызов validate выполняется полиморфно через базовый интерфейс.
    const ValidationResult result = validators_[validatorIndex]->validate(address);

    const std::string line =
        validators_[validatorIndex]->getFormatName() + " формат: " + address +
        " -> " + (result.valid ? "OK. " : "ОШИБКА. ") + result.message;

    log_.push_back(line);
    std::cout << line << '\n';
}

void SysAdminWorkstation::showLog() const {
    if (log_.empty()) {
        std::cout << "Журнал проверок пуст.\n";
        return;
    }

    std::cout << "\n=== Журнал проверок ===\n";
    for (std::size_t i = 0; i < log_.size(); ++i) {
        std::cout << i + 1 << ". " << log_[i] << '\n';
    }
}
