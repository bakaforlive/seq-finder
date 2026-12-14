#ifndef SEQUENCE_STRUCT_H
#define SEQUENCE_STRUCT_H

#include <stddef.h>

struct sequence {
    char *array;
    size_t count;
    size_t capacity;
};

struct sequence *sequence_init();
int sequence_putchar(struct sequence **seq, int ch);
size_t sequence_length(const struct sequence *seq);
const char *sequence_getarr(const struct sequence *seq);
void sequence_destroy(struct sequence *seq);

#endif
