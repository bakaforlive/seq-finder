#include "sequence_array.h"
#include <stdlib.h>
#include <stddef.h>

#define INITIAL_CAP 8

struct sequence_array *sequence_array_init() {
    struct sequence_array *seq_array = malloc(sizeof(struct sequence_array));
    if (seq_array == NULL) return NULL;

    seq_array->seq = malloc(sizeof(struct sequence *)*INITIAL_CAP);
    if (seq_array->seq == NULL) {
        free(seq_array);
        return NULL;
    }

    seq_array->count = 0;
    seq_array->capacity = INITIAL_CAP;

    return seq_array;
}

int sequence_array_push(struct sequence_array *seq_array,
        struct sequence *seq) {
    if (seq_array == NULL || seq == NULL) return -1;

    if (seq_array->count == seq_array->capacity) {
        struct sequence **tmp = realloc(seq_array->seq,
                (seq_array->capacity*2)*sizeof(struct sequence *));
        if (tmp == NULL) return -1;

        seq_array->capacity *= 2;
        seq_array->seq = tmp;
    }
    seq_array->seq[seq_array->count] = seq;
    seq_array->count++;
    return 0;
}

const struct sequence *sequence_array_getseq(const struct sequence_array *seq_array,
        size_t index) {
    if (seq_array == NULL || seq_array->count <= index) return NULL;
    return seq_array->seq[index];
}

size_t sequence_array_length(const struct sequence_array *seq_array) {
    if (seq_array == NULL) return 0;

    return seq_array->count;
}

void sequence_array_destroy(struct sequence_array *seq_array) {
    if (seq_array == NULL) return;

    for (size_t i = 0; i < seq_array->count; i++) {
        sequence_destroy(seq_array->seq[i]);
    }

    free(seq_array->seq);
    free(seq_array);
}
