#pragma once

#include <memory>
#include <string>
#include <vector>
#include "validators.h"

class SysAdminWorkstation {
public:
    SysAdminWorkstation();

    void checkAddress(std::size_t validatorIndex, const std::string& address);
    void showLog() const;

private:
    std::vector<std::unique_ptr<IAddressValidator>> validators_;
    std::vector<std::string> log_;
};
