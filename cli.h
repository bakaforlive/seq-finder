#ifndef CLI_H
#define CLI_H

#include "core.h"

/* Checks an argument and returns sequence_type user intended. 
 * Returns UNDEFINED if user's intent couldn't be recognized. */
enum sequence_type parse_arg(const char *arg);

void print_docs();

#endif
