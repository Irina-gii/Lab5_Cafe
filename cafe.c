#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "cafe.h"

int readLine(FILE* file, char* text) {
    int ch;
    size_t len;

    if (fgets(text, MAX, file) == NULL)
        return 0;

    len = strlen(text);

    if (len > 0 && text[len - 1] == '\n')
        text[--len] = '\0';
    else {
        ch = fgetc(file);

        if (ch != '\n' && ch != EOF) {
            while (ch != '\n' && ch != EOF)
                ch = fgetc(file);
            return -1;
        }
    }

    if (len > 0 && text[len - 1] == '\r')
        text[len - 1] = '\0';

    return 1;
}

void trim(char* text) {
    char* start = text;
    size_t len;

    while (isspace((unsigned char)*start))
        start++;

    memmove(text, start, strlen(start) + 1);

    len = strlen(text);

    while (len > 0 && isspace((unsigned char)text[len - 1]))
        text[--len] = '\0';
}

int number(char* text, int min, int max, int* value) {
    char* end;
    long n;

    errno = 0;
    n = strtol(text, &end, 10);

    if (end == text)
        return 0;

    while (isspace((unsigned char)*end))
        end++;

    if (*end != '\0' || errno == ERANGE || n < min || n > max)
        return 0;

    *value = (int)n;
    return 1;
}

int readNumber( const char* prompt, int min, int max, int* value) {
    char text[MAX];
    int result;

    while (1) {
        printf("%s", prompt);
        result = readLine(stdin, text);

        if (result == 0)
            return 0;

        trim(text);

        if (result == 1 && number(text, min, max, value))
            return 1;

        printf("Неверное значение.\n");
    }
}

int readText(const char* prompt, char* text) {
    int result;

    while (1) {
        printf("%s", prompt);
        result = readLine(stdin, text);

        if (result == 0)
            return 0;

        trim(text);

        if (result == 1 && text[0] != '\0')
            return 1;

        printf("Введите непустой текст.\n");
    }
}

int addToList(Node** head, Dish dish) {
    Node* node = malloc(sizeof(Node));
    Node* p;

    if (node == NULL)
        return 0;

    node->dish = dish;
    node->next = NULL;

    if (*head == NULL)
        *head = node;
    else {
        p = *head;

        while (p->next != NULL)
            p = p->next;

        p->next = node;
    }

    return 1;
}

void showMenu(Node* head) {
    int i = 1;

    if (head == NULL) {
        printf("Меню пустое.\n");
        return;
    }

    while (head != NULL) {
        printf("%d. %s | %s | %d руб.\n",
               i++, head->dish.name,
               head->dish.category, head->dish.price);

        head = head->next;
    }
}

void searchDish(Node* head) {
    char category[MAX];
    int price, found = 0;

    if (!readText("Категория: ", category) ||
        !readNumber("Максимальная цена: ", 1, INT_MAX, &price))
        return;

    while (head != NULL) {
        if (strcmp(head->dish.category, category) == 0 &&
            head->dish.price <= price) {

            printf("%s | %s | %d руб.\n",
                   head->dish.name,
                   head->dish.category,
                   head->dish.price);

            found = 1;
        }

        head = head->next;
    }

    if (!found)
        printf("Блюда не найдены.\n");
}

void addDish(Node** head) {
    Dish dish;

    if (!readText("Название: ", dish.name) ||
        !readText("Категория: ", dish.category) ||
        !readNumber("Цена: ", 1, INT_MAX, &dish.price))
        return;

    if (addToList(head, dish))
        printf("Блюдо добавлено.\n");
    else
        printf("Ошибка памяти.\n");
}

void deleteDish(Node** head) {
    Node *p, *prev = NULL;
    int n, i = 1;

    if (*head == NULL) {
        printf("Меню пустое.\n");
        return;
    }

    showMenu(*head);

    if (!readNumber("Номер блюда: ", 1, INT_MAX, &n))
        return;

    p = *head;

    while (p != NULL && i < n) {
        prev = p;
        p = p->next;
        i++;
    }

    if (p == NULL) {
        printf("Такого блюда нет.\n");
        return;
    }

    if (prev == NULL)
        *head = p->next;
    else
        prev->next = p->next;

    free(p);
    printf("Блюдо удалено.\n");
}

void editDish(Node* head) {
    Dish dish;
    int n, i = 1;

    if (head == NULL) {
        printf("Меню пустое.\n");
        return;
    }

    showMenu(head);

    if (!readNumber("Номер блюда: ", 1, INT_MAX, &n))
        return;

    while (head != NULL && i < n) {
        head = head->next;
        i++;
    }

    if (head == NULL) {
        printf("Такого блюда нет.\n");
        return;
    }

    if (!readText("Новое название: ", dish.name) ||
        !readText("Новая категория: ", dish.category) ||
        !readNumber("Новая цена: ", 1, INT_MAX, &dish.price))
        return;

    head->dish = dish;
    printf("Блюдо изменено.\n");
}

int loadMenu(Node** head) {
    FILE* file = fopen("menu.txt", "r");
    Dish dish;
    char price[MAX];
    int result;

    if (file == NULL)
        return errno == ENOENT;

    while ((result = readLine(file, dish.name)) == 1) {
        if (readLine(file, dish.category) != 1 ||
            readLine(file, price) != 1) {
            fclose(file);
            return 0;
        }

        trim(dish.name);
        trim(dish.category);
        trim(price);

        if (dish.name[0] == '\0' ||
            dish.category[0] == '\0' ||
            !number(price, 1, INT_MAX, &dish.price) ||
            !addToList(head, dish)) {
            fclose(file);
            return 0;
        }
    }

    if (result == -1 || ferror(file)) {
        fclose(file);
        return 0;
    }

    return fclose(file) == 0;
}

int saveMenu(Node* head) {
    FILE* file = fopen("menu.txt", "w");

    if (file == NULL)
        return 0;

    while (head != NULL) {
        if (fprintf(file, "%s\n%s\n%d\n",
                    head->dish.name,
                    head->dish.category,
                    head->dish.price) < 0) {
            fclose(file);
            return 0;
        }

        head = head->next;
    }

    return fclose(file) == 0;
}

void freeMenu(Node* head) {
    Node* p;

    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}