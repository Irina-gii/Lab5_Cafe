#ifndef CAFE_H
#define CAFE_H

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

int readNumber(char* prompt, int min, int max, int* value);
void showMenu(Node* head);
void searchDish(Node* head);
void addDish(Node** head);
void deleteDish(Node** head);
void editDish(Node* head);
int loadMenu(Node** head);
int saveMenu(Node* head);
void freeMenu(Node* head);

#endif