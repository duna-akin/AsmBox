// by duna-akin on 10/06/2025

#include "../include/registers.h"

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

    for (int i = 0; i < REG_SIZE + 1; i++)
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

    int carry = 0;

    // iterate right to left
    for (int i = REG_SIZE - 1; i >= 0; i--)
    {
        // implement full adder
        int a = src1->bits[i] - '0';
        int b = src2->bits[i] - '0';
        int sum = (a) ^ (b) ^ carry;
        dest->bits[i] = (sum == 1) ? '1' : '0';
        carry = (a & b) | (a & carry) | (b & carry);
    }
    dest->bits[REG_SIZE] = '\0';

    // overflow detection
    int sign1 = (src1->bits[0] == '1');
    int sign2 = (src2->bits[0] == '1');
    int sign_result = (dest->bits[0] == '1');

    if ((sign1 == sign2) && (sign_result != sign1))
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

    // --- TBI ---

    return true;
}

bool and_reg(struct Register *dest, const struct Register *src1, const struct Register *src2)
{
    // destination or sources are not initialized
    if (!dest || !src1 || !src2)
    {
        return false;
    }

    for (int i = 0; i <= REG_SIZE; i++)
    {
        if (src1->bits[i] == '0' && src2->bits[i] == '0')
        {
            dest->bits[i] = '0';
        }
        else if (src1->bits[i] == '1' && src2->bits[i] == '0')
        {
            dest->bits[i] = '0';
        }
        else if (src1->bits[i] == '0' && src2->bits[i] == '1')
        {
            dest->bits[i] = '0';
        }
        else if (src1->bits[i] == '1' && src2->bits[i] == '1')
        {
            dest->bits[i] = '1';
        }
        else
        {
            return false;
        }
    }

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
    int i = REG_SIZE;

    while (dest->bits[i] == '0')
    {
        i--;
    }
    i--;

    // flip the remaining
    for (i; i >= 0; i--)
    {
        if (dest->bits[i] == '0')
        {
            dest->bits[i] = '1';
        }
        else if (dest->bits[i] == '1')
        {
            dest->bits[i] = '0';
        }
        else
        {
            return false;
        }
    }

    return true;
}
