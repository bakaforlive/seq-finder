/* Array of sequence structs.
 
   CONTRACTS
 * Calling function must prepare sequence struct before 
   pushing it to sequence array.
 * After pushing sequence struct, sequence array must destroy them after. 
 * When getting sequence struct using function sequence_array_getseq, 
   returned pointer is valid until another push.                          */

#ifndef SEQUENCE_ARRAY_H
#define SEQUENCE_ARRAY_H

#include "sequence_struct.h"
#include <stddef.h>

struct sequence_array {
    struct sequence **seq;
    size_t count;
    size_t capacity;
};

struct sequence_array *sequence_array_init();
int sequence_array_push(struct sequence_array *seq_array, 
        struct sequence *seq);
const struct sequence *sequence_array_getseq(const struct sequence_array *seq_array, 
        size_t index);
size_t sequence_array_length(const struct sequence_array *seq_array);
void sequence_array_destroy(struct sequence_array *seq_array);

#endif
