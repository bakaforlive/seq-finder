#ifndef STR_TABLE_H
#define STR_TABLE_H

#include <stddef.h>

struct str_table {
    char **rows;
    size_t total_rows;
    size_t capacity;
};

struct str_table *str_table_init();
int str_table_appendstr(struct str_table *table, const char *str, 
        size_t str_len);

size_t str_table_length(const struct str_table *table);
char *str_table_get_str(const struct str_table *table, size_t index);

void str_table_destroy(struct str_table *table);
#endif
