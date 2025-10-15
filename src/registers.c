// by duna-akin on 10/06/2025

#include "../include/registers.h"
#include <stdio.h>

static struct Register R0, R1, R2, R3, AC;
static char overflow = '0';

const struct Register *get_R0(void)
{
    return &R0;
}
const struct Register *get_R1(void)
{
    return &R1;
}
const struct Register *get_R2(void)
{
    return &R2;
}
const struct Register *get_R3(void)
{
    return &R3;
}
const struct Register *get_AC(void)
{
    return &AC;
}

char get_overflow(void)
{
    return overflow;
}

void clean_reg(struct Register *dest)
{
    for (int i = 0; i < REG_SIZE; i++)
    {
        dest->bits[i] = '0';
    }

    dest->bits[REG_SIZE] = '\0';
}

const char *get_reg_hex(const struct Register *dest)
{
    static char buf[7]; // 4 hex digits + "0x" + null terminator

    if (!dest)
    {
        buf[0] = '\0';
        return buf;
    }

    // convert 16 bits to 4 hex digits
    char hex_digits[5]; // 4 hex digits + null terminator

    for (int i = 0; i < 4; i++)
    {
        int nibble = 0;
        // each hex digit represents 4 bits
        for (int j = 0; j < 4; j++)
        {
            int bit_index = i * 4 + j;
            if (dest->bits[bit_index] == '1')
            {
                nibble += (1 << (3 - j));
            }
        }

        // convert nibble to hex character
        if (nibble < 10)
        {
            hex_digits[i] = '0' + nibble;
        }
        else
        {
            hex_digits[i] = 'A' + (nibble - 10);
        }
    }

    hex_digits[4] = '\0';
    sprintf(buf, "0x%s", hex_digits);
    return buf;
}

const char *get_reg_dec(const struct Register *dest)
{
    static char buf[8]; // static so it persists after function returns, +1 for sign

    if (!dest)
    {
        buf[0] = '\0';
        return buf;
    }

    int result = 0;

    // convert binary to decimal
    for (int i = 0; i < REG_SIZE; i++)
    {
        if (dest->bits[i] == '1')
        {
            result += (1 << (REG_SIZE - 1 - i));
        }
    }

    // handle two's complement (check if MSB is 1 for negative numbers)
    if (dest->bits[0] == '1')
    {
        result = result - (1 << REG_SIZE); // convert from unsigned to signed
    }

    sprintf(buf, "%d", result);
    return buf;
}

void regs_init(void)
{
    // set all registers to '0' and terminators '\0'
    for (int i = 0; i < REG_SIZE; i++)
    {
        R0.bits[i] = '0';
        R1.bits[i] = '0';
        R2.bits[i] = '0';
        R3.bits[i] = '0';
        AC.bits[i] = '0';
    }

    R0.bits[REG_SIZE] = '\0';
    R1.bits[REG_SIZE] = '\0';
    R2.bits[REG_SIZE] = '\0';
    R3.bits[REG_SIZE] = '\0';
    AC.bits[REG_SIZE] = '\0';

    overflow = '0';
}

bool copy_reg(struct Register *dest, const struct Register *src)
{
    // destination or source are not initialized
    if (!dest || !src)
    {
        return false;
    }

    for (int i = 0; i < REG_SIZE; i++)
    {
        dest->bits[i] = src->bits[i];
    }

    dest->bits[REG_SIZE] = '\0'; // ensure terminator, in case src wasn’t

    return true;
}

bool add_reg(struct Register *dest, const struct Register *src1, const struct Register *src2)
{
    if (!dest || !src1 || !src2)
    {
        return false;
    }

    char carry = '0'; // '0' means no carry, '1' means carry

    // iterate right to left (LSB to MSB)
    for (int i = REG_SIZE - 1; i >= 0; i--)
    {
        char a = src1->bits[i];
        char b = src2->bits[i];
        char sum, new_carry;

        // full adder logic using characters
        if (a == '0' && b == '0' && carry == '0')
        {
            sum = '0';
            new_carry = '0';
        }
        else if ((a == '0' && b == '0' && carry == '1') ||
                 (a == '0' && b == '1' && carry == '0') ||
                 (a == '1' && b == '0' && carry == '0'))
        {
            sum = '1';
            new_carry = '0';
        }
        else if ((a == '1' && b == '1' && carry == '0') ||
                 (a == '1' && b == '0' && carry == '1') ||
                 (a == '0' && b == '1' && carry == '1'))
        {
            sum = '0';
            new_carry = '1';
        }
        else // a == '1' && b == '1' && carry == '1'
        {
            sum = '1';
            new_carry = '1';
        }

        dest->bits[i] = sum;
        carry = new_carry;
    }

    dest->bits[REG_SIZE] = '\0';

    // overflow detection (two’s complement)
    char sign1 = src1->bits[0];
    char sign2 = src2->bits[0];
    char sign_result = dest->bits[0];

    if (sign1 == sign2 && sign_result != sign1)
    {
        overflow = '1';
    }
    else
    {
        overflow = '0';
    }

    return true;
}

bool sub_reg(struct Register *dest, const struct Register *src1, const struct Register *src2)
{
    if (!dest || !src1 || !src2)
    {
        return false;
    }

    // create copy of src2 to negate
    struct Register neg_src2 = *src2;
    int i = REG_SIZE - 1;

    // negate src2 using two's complement
    if (!neg_reg(&neg_src2))
    {
        return false;
    }

    // perform src1 + (-src2)
    return add_reg(dest, src1, &neg_src2);
}

bool and_reg(struct Register *dest, const struct Register *src1, const struct Register *src2)
{
    // destination or sources are not initialized
    if (!dest || !src1 || !src2)
    {
        return false;
    }

    for (int i = 0; i < REG_SIZE; i++)
    {
        // AND: only 1 when both bits are 1
        if (src1->bits[i] == '1' && src2->bits[i] == '1')
        {
            dest->bits[i] = '1';
        }
        else
        {
            dest->bits[i] = '0';
        }
    }

    dest->bits[REG_SIZE] = '\0';
    return true;
}

bool or_reg(struct Register *dest, const struct Register *src1, const struct Register *src2)
{
    // destination or sources are not initialized
    if (!dest || !src1 || !src2)
    {
        return false;
    }

    for (int i = 0; i < REG_SIZE; i++)
    {
        // OR: 0 only when both bits are 0
        if (src1->bits[i] == '0' && src2->bits[i] == '0')
        {
            dest->bits[i] = '0';
        }
        else
        {
            dest->bits[i] = '1';
        }
    }

    dest->bits[REG_SIZE] = '\0';
    return true;
}

bool xor_reg(struct Register *dest, const struct Register *src1, const struct Register *src2)
{
    // destination or sources are not initialized
    if (!dest || !src1 || !src2)
    {
        return false;
    }

    for (int i = 0; i < REG_SIZE; i++)
    {
        // XOR: 0 when bits are same, 1 when different
        if ((src1->bits[i] == '0' && src2->bits[i] == '0') || (src1->bits[i] == '1' && src2->bits[i] == '1'))
        {
            dest->bits[i] = '0';
        }
        else
        {
            dest->bits[i] = '1';
        }
    }

    dest->bits[REG_SIZE] = '\0';
    return true;
}

bool neg_reg(struct Register *dest)
{

    // destination register doesn't exist
    if (!dest)
    {
        return false;
    }

    // start from right and copy until first 1 (including 1)
    int rightmost_one = -1;

    // find the rightmost 1 bit index
    for (int i = REG_SIZE - 1; i >= 0; i--)
    {
        if (dest->bits[i] == '1')
        {
            rightmost_one = i;
            break;
        }
    }

    // if all are 0's than negation is also 0
    if (rightmost_one == -1)
    {
        return true;
    }

    // two's complement negation: keep rightmost 1 and all bits to its right,
    // flip all bits to the left of rightmost 1
    for (int i = rightmost_one - 1; i >= 0; i--)
    {
        if (dest->bits[i] == '1')
        {
            dest->bits[i] = '0';
        }
        else
        {
            dest->bits[i] = '1';
        }
    }

    dest->bits[REG_SIZE] = '\0';
    return true;
}

bool shift_reg_left(struct Register *dest, int amount)
{
    // destination register doesn't exist or amount is illegal
    if (!dest || amount < 0 || amount >= REG_SIZE)
    {
        return false;
    }

    // shift the bits left by `amount`
    for (int i = 0; i < REG_SIZE - amount; i++)
    {
        dest->bits[i] = dest->bits[i + amount];
    }

    // make rightmost bits 0
    for (int i = REG_SIZE - amount; i < REG_SIZE; i++)
    {
        dest->bits[i] = '0';
    }

    dest->bits[REG_SIZE] = '\0';
    return true;
}

bool shift_reg_right(struct Register *dest, int amount)
{
    // destination register doesn't exist or amount is illegal
    if (!dest || amount < 0 || amount >= REG_SIZE)
    {
        return false;
    }

    // shift bits right by `amount` starting from right
    for (int i = REG_SIZE - 1; i >= amount; i--)
    {
        dest->bits[i] = dest->bits[i - amount];
    }

    // fill leftmost bits with 0
    for (int i = 0; i < amount; i++)
    {
        dest->bits[i] = '0';
    }

    dest->bits[REG_SIZE] = '\0';
    return true;
}
