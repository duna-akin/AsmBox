// by duna-akin on 10/06/2025
// register manipulation functions (R0- R3, AC; each REG_SIZE bit two's complement)

#ifndef REGISTERS_H
#define REGISTERS_H

// for modular testing purposes, most functions return true when achieved successfully and false when failure
#include <stdbool.h>
#include <stdio.h>

// macro to ensure consistency
#define REG_SIZE 16

struct Register
{
    char bits[REG_SIZE + 1]; // 16 char vals of '0' or '1' + '\0' terminator
};

// read-only accessors for hidden module state
const struct Register *get_R0(void);
const struct Register *get_R1(void);
const struct Register *get_R2(void);
const struct Register *get_R3(void);
const struct Register *get_AC(void);

// returns '0' or '1' based on the overflow 'bit'
char get_overflow(void);

// clean a specific register
void clean_reg(struct Register *dest);

// convert binary to hex representation
const char *get_reg_hex(const struct Register *dest);

// convert binary to dec representation
const char *get_reg_dec(const struct Register *dest);

// initialize (or reset) internal R0–R3, AC, and overflow to zero (one-time startup)
void regs_init(void);

// copy src to dest
bool copy_reg(struct Register *dest, const struct Register *src);

// add src1 and src2 then assign result to dest
bool add_reg(struct Register *dest, const struct Register *src1, const struct Register *src2);

// subtract src2 from src1 and assign result to dest
bool sub_reg(struct Register *dest, const struct Register *src1, const struct Register *src2);

// do 'bitwise' and operation on src1 and src2, assign result to dest
bool and_reg(struct Register *dest, const struct Register *src1, const struct Register *src2);

// do 'bitwise' or operation on src1 and src2, assign result to dest
bool or_reg(struct Register *dest, const struct Register *src1, const struct Register *src2);

// do 'bitwise' xor operation on src1 and src2, assign result to dest
bool xor_reg(struct Register *dest, const struct Register *src1, const struct Register *src2);

// negate dest register via two's complement
bool neg_reg(struct Register *dest);

// shift left by amount
bool shift_reg_left(struct Register *dest, int amount);

// shift right by amount
bool shift_reg_right(struct Register *dest, int amount);

#endif