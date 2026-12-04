#ifndef CAFE_H
#define CAFE_H

#include <cstddef>
#include <string>
#include <vector>

// Одна запись в базе кафе.
struct Dish {
    std::string name;
    std::string category;
    int price; // целые рубли за порцию
};

bool parsePrice(const std::string& line, int& number);
bool loadMenu(std::vector<Dish>& dishes);
bool saveMenu(const std::vector<Dish>& dishes);
bool readText(const std::string& prompt, std::string& value);
bool readNumber(const std::string& prompt, int& value);
bool readDish(Dish& dish);
void printDish(std::size_t number, const Dish& dish);
void showMenu(const std::vector<Dish>& dishes);
void searchMenu(const std::vector<Dish>& dishes);
int runCafe();

#endif
