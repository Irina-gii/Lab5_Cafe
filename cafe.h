#ifndef CAFE_H
#define CAFE_H

#include <stdio.h>

#define MAX 100

typedef struct {
    char name[MAX];
    char category[MAX];
    int price;
} Dish;

typedef struct Node {
    Dish dish;
    struct Node* next;
} Node;

/* Основные функции */
int readNumber(const char* prompt, int min, int max, int* value);
void showMenu(Node* head);
void searchDish(Node* head);
void addDish(Node** head);
void deleteDish(Node** head);
void editDish(Node* head);
int loadMenu(Node** head);
int saveMenu(Node* head);
void freeMenu(Node* head);

/* Вспомогательные функции */
int readLine(FILE* file, char* text);
void trim(char* text);
int number(char* text, int min, int max, int* value);
int readText(const char* prompt, char* text);
int addToList(Node** head, Dish dish);

#endif