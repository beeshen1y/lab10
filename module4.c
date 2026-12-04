#include "module4.h"
#include <stdio.h>
#include <string.h>

#define COL_INNER_WIDTH 22  // Ширина содержимого внутри одной колонки (в символах)

// Подсчёт количества символов UTF-8 (чтобы кириллица не ломала выравнивание столбцов)
static int utf8_strlen(const char *s) {
    int len = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if ((s[i] & 0xC0) != 0x80) len++;
    }
    return len;
}

// Печать ячейки с дополнением пробелами справа до нужной визуальной ширины
static void print_padded_cell(FILE *out, const char *text, int width) {
    int vis_len = utf8_strlen(text);
    fprintf(out, " %s", text);
    for (int i = vis_len; i < width; i++) {
        fputc(' ', out);
    }
    fputc(' ', out);
}

// Повторение строки (нужно для символов рамки UTF-8)
static void print_repeat(FILE *out, const char *str, int times) {
    for (int i = 0; i < times; i++) {
        fputs(str, out);
    }
}

// Формирование одной ячейки "#id title" с обрезкой, если название слишком длинное
static void format_task_cell(const Task *t, char *buf, size_t buf_size) {
    char full[256];
    snprintf(full, sizeof(full), "#%d %s", t->id, t->title);

    int vis_len = 0;
    size_t byte_pos = 0;
    while (full[byte_pos] != '\0' && vis_len < COL_INNER_WIDTH && byte_pos + 5 < buf_size) {
        unsigned char c = (unsigned char)full[byte_pos];
        size_t char_bytes = (c < 0x80) ? 1 : ((c & 0xE0) == 0xC0) ? 2 : ((c & 0xF0) == 0xE0) ? 3 : 4;
        if (byte_pos + char_bytes >= buf_size) break;
        for (size_t k = 0; k < char_bytes; k++) {
            buf[byte_pos + k] = full[byte_pos + k];
        }
        byte_pos += char_bytes;
        vis_len++;
    }
    buf[byte_pos] = '\0';
}

static void write_board_to_stream(FILE *out, const Task *tasks, int count) {
    const Task *todo[MAX_TASKS];
    const Task *work[MAX_TASKS];
    const Task *done[MAX_TASKS];
    int n_todo = 0, n_work = 0, n_done = 0;

    if (tasks != NULL && count > 0) {
        for (int i = 0; i < count; i++) {
            if (strcmp(tasks[i].status, "ToDo") == 0 && n_todo < MAX_TASKS) {
                todo[n_todo++] = &tasks[i];
            } else if (strcmp(tasks[i].status, "Work") == 0 && n_work < MAX_TASKS) {
                work[n_work++] = &tasks[i];
            } else if (strcmp(tasks[i].status, "Done") == 0 && n_done < MAX_TASKS) {
                done[n_done++] = &tasks[i];
            }
        }
    }

    int max_rows = n_todo;
    if (n_work > max_rows) max_rows = n_work;
    if (n_done > max_rows) max_rows = n_done;
    if (max_rows == 0) max_rows = 1; // Хотя бы одна пустая строка, если задач нет

    // Верхняя граница как в примере: ┌─ ToDo ──────────┬─ Work ──────────┬─ Done ──────────┐
    fputs("┌─ ToDo ", out);
    print_repeat(out, "─", COL_INNER_WIDTH - 5);
    fputs("┬─ Work ", out);
    print_repeat(out, "─", COL_INNER_WIDTH - 5);
    fputs("┬─ Done ", out);
    print_repeat(out, "─", COL_INNER_WIDTH - 5);
    fputs("┐\n", out);

    // Строки с задачами
    char cell_todo[128], cell_work[128], cell_done[128];
    for (int r = 0; r < max_rows; r++) {
        if (r < n_todo) format_task_cell(todo[r], cell_todo, sizeof(cell_todo));
        else cell_todo[0] = '\0';

        if (r < n_work) format_task_cell(work[r], cell_work, sizeof(cell_work));
        else cell_work[0] = '\0';

        if (r < n_done) format_task_cell(done[r], cell_done, sizeof(cell_done));
        else cell_done[0] = '\0';

        fputs("│", out);
        print_padded_cell(out, cell_todo, COL_INNER_WIDTH);
        fputs("│", out);
        print_padded_cell(out, cell_work, COL_INNER_WIDTH);
        fputs("│", out);
        print_padded_cell(out, cell_done, COL_INNER_WIDTH);
        fputs("│\n", out);
    }

    // Нижняя граница: └──────────────────┴──────────────────┴──────────────────┘
    fputs("└", out);
    print_repeat(out, "─", COL_INNER_WIDTH + 2);
    fputs("┴", out);
    print_repeat(out, "─", COL_INNER_WIDTH + 2);
    fputs("┴", out);
    print_repeat(out, "─", COL_INNER_WIDTH + 2);
    fputs("┘\n", out);
}

void render_and_export_board(const Task *tasks, int count, const char *board_filename) {
    printf("\n");
    write_board_to_stream(stdout, tasks, count);

    if (board_filename == NULL || board_filename[0] == '\0') {
        printf("[Ошибка] Не указано имя файла для выгрузки доски.\n");
        return;
    }

    FILE *fp = fopen(board_filename, "w");
    if (fp == NULL) {
        printf("[Ошибка] Не удалось создать файл '%s'.\n", board_filename);
        return;
    }

    write_board_to_stream(fp, tasks, count);
    fclose(fp);
    printf("[Успех] Отчёт доски выгружен в файл '%s'.\n", board_filename);
}
