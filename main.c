#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "task.h"
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

#ifdef _WIN32
#include <windows.h>
#endif

// Безопасный ввод строки с очисткой буфера
static void read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) != NULL) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
    }
}

// Безопасный ввод целого числа (защита от букв вместо цифр)
static int read_int(const char *prompt, int *out_val) {
    char buf[64];
    char *endptr;
    printf("%s", prompt);
    read_line(buf, sizeof(buf));
    if (buf[0] == '\0') return 0;

    long val = strtol(buf, &endptr, 10);
    if (*endptr != '\0') return 0;
    *out_val = (int)val;
    return 1;
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Task tasks[MAX_TASKS];
    int count = load_tasks("tasks.txt", tasks, MAX_TASKS);
    if (count < 0) {
        count = 0;
    } else {
        printf("Загружено задач из tasks.txt: %d\n", count);
    }

    while (1) {
        printf("\n========= ДОСКА ЗАДАЧ =========\n");
        printf("1. Показать доску и выгрузить в board.txt\n");
        printf("2. Перенести задачу между колонками\n");
        printf("3. Показать задачи по приоритету\n");
        printf("4. Показать задачи по сроку\n");
        printf("5. Показать просроченные задачи\n");
        printf("6. Сохранить изменения в tasks.txt\n");
        printf("0. Выход\n");

        int choice;
        if (!read_int("Выберите действие: ", &choice)) {
            printf("[Ошибка] Введите число от 0 до 6.\n");
            continue;
        }

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            render_and_export_board(tasks, count, "board.txt");
        } else if (choice == 2) {
            int id;
            char new_status[MAX_STATUS_LEN];
            if (!read_int("Введите номер задачи (id): ", &id)) {
                printf("[Ошибка] Номер задачи должен быть числом.\n");
                continue;
            }
            printf("Введите новую колонку (ToDo, Work, Done): ");
            read_line(new_status, sizeof(new_status));
            move_task(tasks, count, id, new_status);
        } else if (choice == 3) {
            show_tasks_by_priority(tasks, count);
        } else if (choice == 4) {
            show_tasks_by_deadline(tasks, count);
        } else if (choice == 5) {
            char cur_date[MAX_DATE_LEN];
            printf("Введите текущую дату (YYYY-MM-DD, например 2026-12-04): ");
            read_line(cur_date, sizeof(cur_date));
            show_overdue_tasks(tasks, count, cur_date);
        } else if (choice == 6) {
            if (save_tasks("tasks.txt", tasks, count)) {
                printf("[Успех] Изменения сохранены в 'tasks.txt'.\n");
            }
        } else {
            printf("[Ошибка] Неизвестный пункт меню.\n");
        }
    }

    return 0;
}
