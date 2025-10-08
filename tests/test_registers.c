// by duna-akin on 10/06/2025

#include <assert.h>
#include <stdio.h>

#include "../include/registers.h"

void main()
{

    printf("Starting register tests...\n");

    // --- test init ---
    regs_init();

    // after init, all bits must be '0'
    const struct Register *r0 = get_R0();
    const struct Register *r1 = get_R1();
    const struct Register *r2 = get_R2();
    const struct Register *r3 = get_R3();
    const struct Register *ac = get_AC();

    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(r0->bits[i] == '0');
        assert(r1->bits[i] == '0');
        assert(r2->bits[i] == '0');
        assert(r3->bits[i] == '0');
        assert(ac->bits[i] == '0');
    }
    assert(get_overflow() == '0');

    printf("regs_init passed\n");

    // --- test copy_reg ---
    struct Register *writable_r1 = (struct Register *)get_R1();
    for (int i = 0; i < REG_SIZE; i++)
    {
        writable_r1->bits[i] = (i % 2 == 0) ? '1' : '0'; // alternating bits
    }
    writable_r1->bits[REG_SIZE] = '\0';
    assert(copy_reg((struct Register *)get_R0(), get_R1()));

    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(r0->bits[i] == r1->bits[i]);
    }
    printf("copy_reg passed\n");
}