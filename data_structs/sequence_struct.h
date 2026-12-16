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

/* Returns a pointer to constant array it's containing. 
 * Pointer is valid until another call of 'sequence_putchar' */
const char *sequence_getarr(const struct sequence *seq);

void sequence_destroy(struct sequence *seq);

#endif
