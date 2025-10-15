// by duna-akin on 10/12/2025

#include "../include/execute.h"

// display registers and their values
void display(void)
{
    printf("    bin--------------    hex---    dec---    overflow: %c\n", get_overflow());
    printf("R0: %s     %s    %s\n", get_R0()->bits, get_reg_hex(get_R0()), get_reg_dec(get_R0()));
    printf("R1: %s     %s    %s\n", get_R1()->bits, get_reg_hex(get_R1()), get_reg_dec(get_R1()));
    printf("R2: %s     %s    %s\n", get_R2()->bits, get_reg_hex(get_R2()), get_reg_dec(get_R2()));
    printf("R3: %s     %s    %s\n", get_R3()->bits, get_reg_hex(get_R3()), get_reg_dec(get_R3()));
    printf("AC: %s     %s    %s\n", get_AC()->bits, get_reg_hex(get_AC()), get_reg_dec(get_AC()));
}

void halt(void)
{
    printf("Program halted.\n");
    exit(0);
}

void clear(void)
{
    regs_init();
}

bool mova(struct Register *dest)
{
    if (!dest || dest == get_AC())
    {
        return false;
    }
    return copy_reg(dest, get_AC());
}

bool mov(struct Register *dest, const struct Register *src)
{
    if (!dest || dest == get_AC())
    {
        return false;
    }
    return copy_reg(dest, src);
}

bool load(struct Register *dest, int immediate)
{
    if (!dest || dest == get_AC())
    {
        return false;
    }

    clean_reg(dest);

    // handle negative numbers using two's complement
    bool is_negative = immediate < 0;
    if (is_negative)
    {
        immediate = -immediate;
    }

    // convert to binary
    for (int i = REG_SIZE - 1; i >= 0 && immediate > 0; i--)
    {
        dest->bits[i] = (immediate & 1) ? '1' : '0';
        immediate >>= 1;
    }

    if (is_negative)
    {
        neg_reg(dest);
    }

    return true;
}

bool add(const struct Register *src1, const struct Register *src2)
{
    return add_reg((struct Register *)get_AC(), src1, src2);
}
