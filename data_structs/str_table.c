#include "str_table.h"
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAP 8

struct str_table *str_table_init() {
    struct str_table *table = malloc(sizeof(struct str_table));
    if (table == NULL) return NULL;

    table->rows = malloc(INITIAL_CAP * sizeof(char *));
    table->total_rows = 0;
    table->capacity = INITIAL_CAP;

    return table;
}

int str_table_appendstr(struct str_table *table, const char *str,
        size_t str_len) {
    if (table == NULL) return -1;

    if (table->capacity == table->total_rows) {
        char **tmp = realloc(table->rows, (table->capacity*2)*sizeof(char *));
        if (tmp == NULL) return -1;
        table->capacity *= 2;
        table->rows = tmp;
    }

    char *str_copy = strdup(str);
    if (str_copy == NULL) return -1;

    table->rows[table->total_rows] = str_copy;
    table->total_rows++;
    return 0;
}

size_t str_table_length(const struct str_table *table) {
    return table->total_rows;
}

char *str_table_get_str(const struct str_table *table, size_t index) {
    return table->rows[index];
}

void str_table_destroy(struct str_table *table) {
    if (table == NULL) return;

    for (size_t i = 0; i < table->total_rows; i++) {
        free(table->rows[i]);
     }

    free(table->rows);
    free(table);
}
