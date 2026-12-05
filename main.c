#include <stdio.h>
#include "cafe.h"

int main() {
    Node* head = NULL;
    int choice;

    if (!loadMenu(&head)) {
        printf("Ошибка загрузки файла.\n");
        freeMenu(head);
        return 1;
    }

    do {
        printf("\n===== КАФЕ =====\n");
        printf("1. Показать меню\n");
        printf("2. Найти блюдо\n");
        printf("3. Добавить блюдо\n");
        printf("4. Удалить блюдо\n");
        printf("5. Изменить блюдо\n");
        printf("0. Выход\n");

        if (!readNumber("Выбор: ", 0, 5, &choice))
            break;

        switch (choice) {
            case 1: showMenu(head); break;
            case 2: searchDish(head); break;
            case 3: addDish(&head); saveMenu(head); break;
            case 4: deleteDish(&head); saveMenu(head); break;
            case 5: editDish(head); saveMenu(head); break;
            case 0: break;
        }

    } while (choice != 0);

    saveMenu(head);
    freeMenu(head);

    return 0;
}