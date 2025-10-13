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
