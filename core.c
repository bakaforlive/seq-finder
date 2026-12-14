#include "core.h"
#include "data_structs/str_table.h"
#include <stdlib.h>

enum sequence_state {
    SEQUENCE_PROCESS,
    SEQUENCE_END,
};

typedef int (*chartype_check_t)(int);

static int is_digit(int ch) {
    if (ch >= '0' && ch <= '9') return ch;
    return 0;
}
static int is_letter(int ch) {
    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) return ch;
    return 0;
}
static int is_capital(int ch) {
    if (ch >= 'A' && ch <= 'Z') return ch;
    return 0;
}
static int is_lower(int ch) {
    if (ch >= 'a' && ch <= 'z') return ch;
    return 0;
}

/* Defines what function pointer to return using enum sequence_type */
static chartype_check_t define_chartype(enum sequence_type char_type) {
    switch (char_type) {
    case NUM:
        return is_digit;
    case LETTER:
        return is_letter;
    case CAPITAL:
        return is_capital;
    case LOWER:
        return is_lower;
    default:
        return NULL;
    }
}

/* Builds sequence_array struct with specified character type. */
struct sequence_array *read_sequences(FILE *f, enum sequence_type char_type) {
    if (f == NULL) {
        return NULL;
    }

    chartype_check_t is_chartype = define_chartype(char_type);
    if (is_chartype == NULL) return NULL;

    struct sequence_array *seq_array = sequence_array_init();
    if (seq_array == NULL) goto cleanup;


    struct sequence *seq = NULL;
    enum sequence_state seq_state = SEQUENCE_END;

    int ch, check;
    while ((ch = fgetc(f)) != EOF) {
        if (is_chartype(ch)) {
            switch (seq_state) {
            case SEQUENCE_END:
                seq = sequence_init();
                if (seq == NULL) goto cleanup;

                seq_state = SEQUENCE_PROCESS;
                check = sequence_putchar(&seq, ch);
                if (check == -1) goto cleanup;
                break;
            case SEQUENCE_PROCESS:
                check = sequence_putchar(&seq, ch);
                if (check == -1) goto cleanup;
                break;
            default:
                goto cleanup;
            }
        } else {
            if (seq_state == SEQUENCE_PROCESS) {
                check = sequence_putchar(&seq, '\0');
                if (check == -1) goto cleanup;
                check = sequence_array_push(seq_array, seq);
                if (check == -1) goto cleanup;
                seq = NULL;
                seq_state = SEQUENCE_END;
            }
        }
    }
    if (seq_state == SEQUENCE_PROCESS) {
        check = sequence_putchar(&seq, '\0');
        if (check == -1) goto cleanup;
        check = sequence_array_push(seq_array, seq);
        if (check == -1) goto cleanup;

        seq = NULL;
    }

    return seq_array;
cleanup:
    sequence_destroy(seq);
    sequence_array_destroy(seq_array);
    return NULL;
}

/* finds and adds longest sequences in sequence_array to str_table */
struct str_table *find_longest_seqs(struct sequence_array *seq_array) {
    if (seq_array == NULL) return NULL;

    int check;
    const struct sequence *max = sequence_array_getseq(seq_array, 0);

    for (size_t i = 0; i < sequence_array_length(seq_array); i++) {
        const struct sequence *curr = sequence_array_getseq(seq_array, i);
        if (sequence_length(curr) > sequence_length(max)) {
            max = curr;
        }
    }

    struct str_table *table = str_table_init();
    if (table == NULL) return NULL;

    check = str_table_appendstr(table, sequence_getarr(max),
            sequence_length(max));
    if (check == -1) {
        str_table_destroy(table);
        return NULL;
    }

    for (size_t i = 0; i < sequence_array_length(seq_array); i++) {
        const struct sequence *curr = sequence_array_getseq(seq_array, i);
        if (curr != max && sequence_length(curr) == sequence_length(max)) {
            check = str_table_appendstr(table, sequence_getarr(curr),
                    sequence_length(max));
            if (check == -1) {
                str_table_destroy(table);
                return NULL;
            }
        }
    }
    return table;
}
