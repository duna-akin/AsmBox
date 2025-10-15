// by duna-akin on 10/12/2025

#ifndef EXECUTE_H
#define EXECUTE_H

// for modular testing purposes, most functions return true when achieved successfully and false when failure
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "registers.h"

// display registers and their values
void display(void);

// terminate program
void halt(void);

// reset registers and overflow bit
void clear(void);

// move value in AC to dest (R[dest] <= R[AC])
bool mova(struct Register *dest);

// move value in src to dest (R[dest] <= R[src])
bool mov(struct Register *dest, const struct Register *src);

// load immediate value to dest (R[dest] <= immediate)
bool load(struct Register *dest, int immediate);

// add two registers together and store in AC (R[AC] <= R[src1] + R[src2])
bool add(const struct Register *src1, const struct Register *src2);

// subtract two registers and store in AC (R[AC] <= R[src1] - R[src2])
bool sub(const struct Register *src1, const struct Register *src2);

// and two registers and store in AC (R[AC] <= R[src1] & R[src2])
bool and_op(const struct Register *src1, const struct Register *src2);

// R[AC] <= R[a] | R[b]
bool or_op(const struct Register *a, const struct Register *b);

// R[AC] <= R[a] ^ R[b]
bool xor_op(const struct Register *a, const struct Register *b);

// R[reg] <= -R[reg]
bool neg(struct Register *reg);

// R[reg] <<= shift
bool shl(struct Register *reg, int shift);

// R[reg] >>= shift
bool shr(struct Register *reg, int shift);

#endif