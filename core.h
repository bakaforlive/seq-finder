#ifndef CORE_H
#define CORE_H

#include <stdio.h>
#include <stdlib.h>
#include "data_structs/sequence_array.h"
#include "data_structs/str_table.h"

/* COMPLEX VARIABLE TYPES */
enum sequence_type {
    UNDEFINED,
    NUM,
    LETTER,
    CAPITAL,
    LOWER,
    HELP,
};

/* FUNCTIONS */
struct sequence_array *read_sequences(FILE *f, enum sequence_type char_type);

struct str_table *find_longest_seqs(struct sequence_array *seq_array);

#endif
