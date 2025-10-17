// by duna-akin on 10/15/2025

#ifndef FETCH_DECODE_H
#define FETCH_DECODE_H

#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include "registers.h"
#include "execute.h"

// convert string names of regs to actual reg pointers
const struct Register *parse_register(const char *reg_name);

// parse string immediate val to num
bool parse_immediate(const char *value_str, int *result);

// parse and execute a complete command line
bool parse_and_execute(const char *input);

// main command loop to read input and process commands until halt
void command_loop(void);

// helper to skip whitespace
const char *skip_whitespace(const char *str);

// helper function to extract next token
bool get_next_token(const char **input, char *token, int max_len);

#endif