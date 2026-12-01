#include <iostream>
#include <limits>
#include <string>
#include "workstation.h"

int main() {
    SysAdminWorkstation workstation;

    while (true) {
        std::cout << "\n=== АРМ системного администратора ===\n"
                  << "Проверка IPv4-адресов\n"
                  << "1. Десятичный формат\n"
                  << "2. Восьмеричный формат\n"
                  << "3. Шестнадцатеричный формат\n"
                  << "4. Журнал проверок\n"
                  << "0. Выход\n"
                  << "Ваш выбор: ";

        std::string choice;
        if (!std::getline(std::cin, choice)) {
            break;
        }

        if (choice == "0") {
            break;
        }

        if (choice == "4") {
            workstation.showLog();
            continue;
        }

        if (choice == "1" || choice == "2" || choice == "3") {
            std::cout << "Введите IPv4-адрес: ";
            std::string address;
            if (!std::getline(std::cin, address)) {
                break;
            }

            const std::size_t index = static_cast<std::size_t>(choice[0] - '1');
            workstation.checkAddress(index, address);
        } else {
            std::cout << "Ошибка: выберите пункт от 0 до 4.\n";
        }
    }

    std::cout << "Программа завершена.\n";
    return 0;
}
