/* ABOUT
 * Finds the longest sequence of user-specified character type in input
 * and prints it.
 * if the longest sequences are more than 1, prints all of them.
 * Has no limit for input.
 *
 * Using dynamic array of 'sequence' structs and character matrix.
*/

#include "cli.h"
#include "core.h"
#include "data_structs/sequence_struct.h"

#define ARGS_REQUIRED 2

enum program_state {
    SUCCESS,
    FAIL,
};

int main(int argc, char **argv) {
    if (argc < ARGS_REQUIRED) {
        fputs("Requires 1 argument: type of sequence.\n"
                "Type './seq_finder --help' for more details.\n", stderr);
        return 1;
    }

    enum program_state prog_state = FAIL;

    enum sequence_type seq_type = parse_arg(argv[1]);
    if (seq_type == UNDEFINED) {
        fputs("Undefined argument.\n"
                "Type './seq_finder --help' for more details.\n", stderr);
        return 2;
    }
    if (seq_type == HELP) {
        print_docs();
        return 0;
    }
    // up there is cli parsing

    // down there is core logic
    struct str_table *longest_seq_array = NULL;
    struct sequence_array *seq_array = NULL;

    seq_array = read_sequences(stdin, seq_type);
    if (seq_array == NULL) {
        perror("Failed to handle input");
        goto cleanup;
    }
    if (seq_array->count == 0) {
        prog_state = SUCCESS;
        goto cleanup;
    }

    longest_seq_array = find_longest_seqs(seq_array);
    if (longest_seq_array == NULL) {
        perror("Failed to find longest sequences");
        goto cleanup;
    }

    size_t array_len = str_table_length(longest_seq_array);
    for (size_t i = 0; i < array_len; i++) {
        printf("%s ", str_table_get_str(longest_seq_array, i));
    }
    putchar('\n');

    prog_state = SUCCESS;
    goto cleanup;

cleanup:
    sequence_array_destroy(seq_array);
    str_table_destroy(longest_seq_array);
    if (prog_state == FAIL) {
        return 3;
    }
    return 0;
}
