#include "cafe.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

const string fileName = "menu.txt";

// После числа допускаются только пробелы. Так «120abc» не станет ценой 120.
bool parsePrice(const string& line, int& number) {
    istringstream input(line);
    char extra;
    return (input >> number) && number > 0 && !(input >> extra);
}

bool loadMenu(vector<Dish>& dishes) {
    ifstream file(fileName);
    if (!file) {
        error_code error;
        bool exists = filesystem::exists(fileName, error);
        return !exists && !error; // При первом запуске база может отсутствовать.
    }

    Dish dish;
    string priceLine;
    while (getline(file, dish.name)) {
        if (!getline(file, dish.category) || !getline(file, priceLine)
            || dish.name.find_first_not_of(" \t\r") == string::npos
            || dish.category.find_first_not_of(" \t\r") == string::npos
            || !parsePrice(priceLine, dish.price)) {
            cerr << "Ошибка в записи № " << dishes.size() + 1 << ".\n";
            return false;
        }
        dishes.push_back(dish);
    }
    return file.eof() && !file.bad();
}

bool saveMenu(const vector<Dish>& dishes) {
    // Сначала записываем отдельный файл, чтобы сохранить старую базу при ошибке.
    string tempName = fileName + ".tmp";
    ofstream file(tempName);
    for (const Dish& dish : dishes) {
        file << dish.name << '\n' << dish.category << '\n' << dish.price << '\n';
    }
    file.close();
    if (!file) return false;

    error_code error;
    filesystem::rename(tempName, fileName, error);
    return !error;
}

bool readText(const string& prompt, string& value) {
    cout << prompt;
    while (getline(cin, value)) {
        if (value.find_first_not_of(" \t\r") != string::npos) return true;
        cout << "Пустая строка. Введите текст: ";
    }
    return false;
}

bool readNumber(const string& prompt, int& value) {
    string line;
    cout << prompt;
    while (getline(cin, line)) {
        istringstream input(line);
        char extra;
        if ((input >> value) && !(input >> extra)) return true;
        cout << "Введите целое число: ";
    }
    return false;
}

bool readDish(Dish& dish) {
    if (!readText("Название: ", dish.name)) return false;
    if (!readText("Категория: ", dish.category)) return false;
    while (readNumber("Цена в рублях: ", dish.price)) {
        if (dish.price > 0) return true;
        cout << "Цена должна быть больше нуля.\n";
    }
    return false;
}

void printDish(size_t number, const Dish& dish) {
    cout << number << ". " << dish.name << " | " << dish.category
         << " | " << dish.price << " руб.\n";
}

void showMenu(const vector<Dish>& dishes) {
    if (dishes.empty()) cout << "Меню пока пусто.\n";
    for (size_t i = 0; i < dishes.size(); ++i) {
        printDish(i + 1, dishes[i]);
    }
}

void searchMenu(const vector<Dish>& dishes) {
    if (dishes.empty()) {
        cout << "Меню пока пусто.\n";
        return;
    }
    string category;
    int maxPrice;
    if (!readText("Категория (точно как в меню): ", category)) return;
    if (!readNumber("Максимальная цена в рублях: ", maxPrice)) return;

    bool found = false;
    for (size_t i = 0; i < dishes.size(); ++i) {
        const Dish& dish = dishes[i];
        if (dish.category == category && dish.price <= maxPrice) {
            printDish(i + 1, dish);
            found = true;
        }
    }
    if (!found) cout << "Подходящих блюд нет.\n";
}

int runCafe() {
    vector<Dish> dishes;
    if (!loadMenu(dishes)) {
        cerr << "Не удалось прочитать menu.txt. Проверьте файл.\n";
        return 1;
    }

    while (true) {
        cout << "\n1. Показать меню кафе\n2. Найти по категории и цене\n"
             << "3. Добавить блюдо\n4. Удалить блюдо\n5. Изменить блюдо\n0. Выход\n";
        int choice;
        if (!readNumber("Ваш выбор: ", choice) || choice == 0) break;

        if (choice == 1) {
            showMenu(dishes);
        } else if (choice == 2) {
            searchMenu(dishes);
        } else if (choice == 3) {
            Dish dish;
            if (!readDish(dish)) break;
            dishes.push_back(dish);
        } else if (choice == 4 || choice == 5) {
            showMenu(dishes);
            if (dishes.empty()) continue;
            int number;
            if (!readNumber("Номер блюда: ", number)) break;
            if (number < 1 || static_cast<size_t>(number) > dishes.size()) {
                cout << "Такого номера нет.\n";
                continue;
            }
            // На экране номера начинаются с 1, в массиве индексы начинаются с 0.
            int index = number - 1;
            if (choice == 4) {
                dishes.erase(dishes.begin() + index);
            } else {
                Dish replacement;
                if (!readDish(replacement)) break;
                dishes[index] = replacement;
            }
        } else {
            cout << "Выберите пункт от 0 до 5.\n";
        }

        if (choice >= 3 && choice <= 5) {
            if (!saveMenu(dishes)) {
                cerr << "Изменение не сохранено. Проверьте доступ к файлу.\n";
                return 1;
            }
            cout << "Изменение сохранено.\n";
        }
    }
    return 0;
}
