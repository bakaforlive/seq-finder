#include "sequence_struct.h"
#include <stdlib.h>

#define INITIAL_CAP 8

struct sequence *sequence_init() {
    struct sequence *seq = malloc(sizeof(struct sequence));
    if (seq == NULL) return NULL;

    seq->array = malloc(INITIAL_CAP);
    if (seq->array == NULL) {
        free(seq);
        return NULL;
    }

    seq->count = 0;
    seq->capacity = INITIAL_CAP;

    return seq;
}

int sequence_putchar(struct sequence **seq, int ch) {
    if (*seq == NULL) return -1;

    if ((*seq)->count == (*seq)->capacity) {
        char *tmp = realloc((*seq)->array, (*seq)->capacity*2);
        if (tmp == NULL) return -1;

        (*seq)->capacity *= 2;
        (*seq)->array = tmp;
    }
    (*seq)->array[(*seq)->count] = (char)ch;
    (*seq)->count++;
    return 0;
}

size_t sequence_length(const struct sequence *seq) {
    return seq->count;
}

const char *sequence_getarr(const struct sequence *seq) {
    if (seq == NULL) return NULL;
    return seq->array;
}

void sequence_destroy(struct sequence *seq) {
    if (seq == NULL) return;

    free(seq->array);
    free(seq);
}
