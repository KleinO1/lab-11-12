#include <algorithm>
#include <iostream>
#include <iterator>
#include <list>
#include <string>
#include <vector>

void show(const std::list<std::string>& items) {
    if (items.empty()) {
        std::cout << "Инвентарь пуст" << std::endl;
        return;
    }

    std::cout << "Инвентарь:" << std::endl;

    int number = 1;
    for (std::list<std::string>::const_iterator it = items.begin(); it != items.end(); ++it) {
        std::cout << number << ". " << *it << std::endl;
        ++number;
    }
}

int main() {
    std::list<std::string> inventory;
    int command = -1;

    while (command != 0) {
        std::cout << std::endl;
        std::cout << "1 - добавить предмет" << std::endl;
        std::cout << "2 - удалить предмет" << std::endl;
        std::cout << "3 - показать инвентарь" << std::endl;
        std::cout << "0 - выход" << std::endl;
        std::cout << "Команда: ";

        std::cin >> command;

        if (command == 1) {
            std::string name;
            std::cout << "Название предмета: ";
            std::cin >> name;

            std::vector<std::string> added;
            added.push_back(name);

            std::copy(added.begin(), added.end(), std::back_inserter(inventory));

            std::cout << "Предмет добавлен" << std::endl;
        } else if (command == 2) {
            std::string name;
            std::cout << "Что удалить: ";
            std::cin >> name;

            std::list<std::string>::iterator it = std::find(inventory.begin(), inventory.end(), name);

            if (it != inventory.end()) {
                inventory.erase(it);
                std::cout << "Предмет удалён" << std::endl;
            } else {
                std::cout << "Такого предмета нет" << std::endl;
            }
        } else if (command == 3) {
            show(inventory);
        } else if (command != 0) {
            std::cout << "Неизвестная команда" << std::endl;
        }
    }

    return 0;
}