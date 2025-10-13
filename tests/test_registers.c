// by duna-akin on 10/06/2025

#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../include/registers.h"

int main()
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

    // --- test add_reg ---

    // test 1: simple addition - 1 + 1 = 2
    regs_init(); // reset all registers
    struct Register *writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    struct Register *writable_r2 = (struct Register *)get_R2();

    // set R0 = 1 (0000000000000001)
    for (int i = 0; i < REG_SIZE - 1; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 1] = '1';
    writable_r0->bits[REG_SIZE] = '\0';

    // set R1 = 1 (0000000000000001)
    for (int i = 0; i < REG_SIZE - 1; i++)
    {
        writable_r1->bits[i] = '0';
    }
    writable_r1->bits[REG_SIZE - 1] = '1';
    writable_r1->bits[REG_SIZE] = '\0';

    // R2 = R0 + R1 should be 2 (0000000000000010)
    assert(add_reg(writable_r2, get_R0(), get_R1()));
    assert(writable_r2->bits[REG_SIZE - 2] == '1'); // bit 14 should be 1
    assert(writable_r2->bits[REG_SIZE - 1] == '0'); // bit 15 should be 0
    for (int i = 0; i < REG_SIZE - 2; i++)
    {
        assert(writable_r2->bits[i] == '0'); // all other bits should be 0
    }
    assert(get_overflow() == '0'); // no overflow
    printf("add_reg test 1 (1 + 1 = 2) passed\n");

    // test 2: addition with carry - 3 + 5 = 8
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = 3 (0000000000000011)
    for (int i = 0; i < REG_SIZE - 2; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 2] = '1';
    writable_r0->bits[REG_SIZE - 1] = '1';
    writable_r0->bits[REG_SIZE] = '\0';

    // set R1 = 5 (0000000000000101)
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        writable_r1->bits[i] = '0';
    }
    writable_r1->bits[REG_SIZE - 3] = '1';
    writable_r1->bits[REG_SIZE - 2] = '0';
    writable_r1->bits[REG_SIZE - 1] = '1';
    writable_r1->bits[REG_SIZE] = '\0';

    // R2 = R0 + R1 should be 8 (0000000000001000)
    assert(add_reg(writable_r2, get_R0(), get_R1()));
    assert(writable_r2->bits[REG_SIZE - 4] == '1'); // bit 12 should be 1
    for (int i = 0; i < REG_SIZE - 4; i++)
    {
        assert(writable_r2->bits[i] == '0'); // upper bits should be 0
    }
    for (int i = REG_SIZE - 3; i < REG_SIZE; i++)
    {
        assert(writable_r2->bits[i] == '0'); // lower bits should be 0
    }
    assert(get_overflow() == '0'); // no overflow
    printf("add_reg test 2 (3 + 5 = 8) passed\n");

    // test 3: adding zero
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = 7 (0000000000000111)
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 3] = '1';
    writable_r0->bits[REG_SIZE - 2] = '1';
    writable_r0->bits[REG_SIZE - 1] = '1';
    writable_r0->bits[REG_SIZE] = '\0';

    // R1 stays 0 (already initialized to 0)

    // R2 = R0 + R1 should be 7
    assert(add_reg(writable_r2, get_R0(), get_R1()));
    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(writable_r2->bits[i] == writable_r0->bits[i]);
    }
    assert(get_overflow() == '0'); // no overflow
    printf("add_reg test 3 (7 + 0 = 7) passed\n");

    // test 4: test for overflow with large positive numbers
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();

    // set both R0 and R1 to maximum positive value (0111111111111111)
    writable_r0->bits[0] = '0'; // sign bit
    writable_r1->bits[0] = '0'; // sign bit
    for (int i = 1; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = '1';
        writable_r1->bits[i] = '1';
    }
    writable_r0->bits[REG_SIZE] = '\0';
    writable_r1->bits[REG_SIZE] = '\0';

    // adding two max positive numbers should overflow
    assert(add_reg(writable_r2, get_R0(), get_R1()));
    assert(get_overflow() == '1'); // should detect overflow
    printf("add_reg test 4 (overflow detection) passed\n");

    // test 5: test with NULL pointers
    assert(!add_reg(NULL, get_R0(), get_R1()));    // should return false
    assert(!add_reg(writable_r2, NULL, get_R1())); // should return false
    assert(!add_reg(writable_r2, get_R0(), NULL)); // should return false
    printf("add_reg test 5 (NULL pointer handling) passed\n");

    // ...existing code...

    printf("All add_reg tests passed!\n");

    // --- test sub_reg ---
    printf("Starting sub_reg tests...\n");

    // test 1: simple subtraction - 5 - 3 = 2
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = 5 (0000000000000101)
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 3] = '1'; // bit 13
    writable_r0->bits[REG_SIZE - 2] = '0'; // bit 14
    writable_r0->bits[REG_SIZE - 1] = '1'; // bit 15
    writable_r0->bits[REG_SIZE] = '\0';

    // set R1 = 3 (0000000000000011)
    for (int i = 0; i < REG_SIZE - 2; i++)
    {
        writable_r1->bits[i] = '0';
    }
    writable_r1->bits[REG_SIZE - 2] = '1'; // bit 14
    writable_r1->bits[REG_SIZE - 1] = '1'; // bit 15
    writable_r1->bits[REG_SIZE] = '\0';

    // R2 = R0 - R1 should be 2 (0000000000000010)
    assert(sub_reg(writable_r2, get_R0(), get_R1()));
    assert(writable_r2->bits[REG_SIZE - 2] == '1'); // bit 14 should be 1
    assert(writable_r2->bits[REG_SIZE - 1] == '0'); // bit 15 should be 0
    for (int i = 0; i < REG_SIZE - 2; i++)
    {
        assert(writable_r2->bits[i] == '0'); // all other bits should be 0
    }
    printf("sub_reg test 1 (5 - 3 = 2) passed\n");

    // test 2: subtract from zero - 0 - 5 = -5
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();

    // R0 stays 0 (already initialized)

    // set R1 = 5 (0000000000000101)
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        writable_r1->bits[i] = '0';
    }
    writable_r1->bits[REG_SIZE - 3] = '1';
    writable_r1->bits[REG_SIZE - 2] = '0';
    writable_r1->bits[REG_SIZE - 1] = '1';
    writable_r1->bits[REG_SIZE] = '\0';

    // R2 = R0 - R1 should be -5 (1111111111111011)
    assert(sub_reg(writable_r2, get_R0(), get_R1()));
    assert(writable_r2->bits[0] == '1');            // sign bit should be 1 (negative)
    assert(writable_r2->bits[REG_SIZE - 3] == '0'); // bit 13 should be 0
    assert(writable_r2->bits[REG_SIZE - 2] == '1'); // bit 14 should be 1
    assert(writable_r2->bits[REG_SIZE - 1] == '1'); // bit 15 should be 1
    printf("sub_reg test 2 (0 - 5 = -5) passed\n");

    // test 3: subtract itself - 7 - 7 = 0
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = 7 (0000000000000111)
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 3] = '1';
    writable_r0->bits[REG_SIZE - 2] = '1';
    writable_r0->bits[REG_SIZE - 1] = '1';
    writable_r0->bits[REG_SIZE] = '\0';

    // R2 = R0 - R0 should be 0
    assert(sub_reg(writable_r2, get_R0(), get_R0()));
    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(writable_r2->bits[i] == '0');
    }
    printf("sub_reg test 3 (7 - 7 = 0) passed\n");

    // test 4: positive - negative = positive (3 - (-2) = 5)
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = 3 (0000000000000011)
    for (int i = 0; i < REG_SIZE - 2; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 2] = '1';
    writable_r0->bits[REG_SIZE - 1] = '1';
    writable_r0->bits[REG_SIZE] = '\0';

    // set R1 = -2 (1111111111111110)
    writable_r1->bits[0] = '1'; // sign bit
    for (int i = 1; i < REG_SIZE - 1; i++)
    {
        writable_r1->bits[i] = '1';
    }
    writable_r1->bits[REG_SIZE - 1] = '0'; // LSB is 0
    writable_r1->bits[REG_SIZE] = '\0';

    // R2 = R0 - R1 should be 5 (0000000000000101)
    assert(sub_reg(writable_r2, get_R0(), get_R1()));
    assert(writable_r2->bits[REG_SIZE - 3] == '1'); // bit 13
    assert(writable_r2->bits[REG_SIZE - 2] == '0'); // bit 14
    assert(writable_r2->bits[REG_SIZE - 1] == '1'); // bit 15
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        assert(writable_r2->bits[i] == '0');
    }
    printf("sub_reg test 4 (3 - (-2) = 5) passed\n");

    // test 5: test with NULL pointers
    assert(!sub_reg(NULL, get_R0(), get_R1()));    // should return false
    assert(!sub_reg(writable_r2, NULL, get_R1())); // should return false
    assert(!sub_reg(writable_r2, get_R0(), NULL)); // should return false
    printf("sub_reg test 5 (NULL pointer handling) passed\n");

    // ...existing code...

    printf("All sub_reg tests passed!\n");

    // --- test or_reg ---
    printf("Starting or_reg tests...\n");

    // test 1: basic OR operation - 5 | 3 = 7
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = 5 (0000000000000101)
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 3] = '1'; // bit 13
    writable_r0->bits[REG_SIZE - 2] = '0'; // bit 14
    writable_r0->bits[REG_SIZE - 1] = '1'; // bit 15
    writable_r0->bits[REG_SIZE] = '\0';

    // set R1 = 3 (0000000000000011)
    for (int i = 0; i < REG_SIZE - 2; i++)
    {
        writable_r1->bits[i] = '0';
    }
    writable_r1->bits[REG_SIZE - 2] = '1'; // bit 14
    writable_r1->bits[REG_SIZE - 1] = '1'; // bit 15
    writable_r1->bits[REG_SIZE] = '\0';

    // R2 = R0 | R1 should be 7 (0000000000000111)
    assert(or_reg(writable_r2, get_R0(), get_R1()));
    assert(writable_r2->bits[REG_SIZE - 3] == '1'); // bit 13 should be 1
    assert(writable_r2->bits[REG_SIZE - 2] == '1'); // bit 14 should be 1
    assert(writable_r2->bits[REG_SIZE - 1] == '1'); // bit 15 should be 1
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        assert(writable_r2->bits[i] == '0'); // all other bits should be 0
    }
    printf("or_reg test 1 (5 | 3 = 7) passed\n");

    // test 2: OR with zero - 12 | 0 = 12
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = 12 (0000000000001100)
    for (int i = 0; i < REG_SIZE - 4; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 4] = '1'; // bit 12
    writable_r0->bits[REG_SIZE - 3] = '1'; // bit 13
    writable_r0->bits[REG_SIZE - 2] = '0'; // bit 14
    writable_r0->bits[REG_SIZE - 1] = '0'; // bit 15
    writable_r0->bits[REG_SIZE] = '\0';

    // R1 stays 0 (already initialized)

    // R2 = R0 | R1 should be 12
    assert(or_reg(writable_r2, get_R0(), get_R1()));
    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(writable_r2->bits[i] == writable_r0->bits[i]);
    }
    printf("or_reg test 2 (12 | 0 = 12) passed\n");

    // test 3: OR with itself - 10 | 10 = 10
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = 10 (0000000000001010)
    for (int i = 0; i < REG_SIZE - 4; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 4] = '1'; // bit 12
    writable_r0->bits[REG_SIZE - 3] = '0'; // bit 13
    writable_r0->bits[REG_SIZE - 2] = '1'; // bit 14
    writable_r0->bits[REG_SIZE - 1] = '0'; // bit 15
    writable_r0->bits[REG_SIZE] = '\0';

    // R2 = R0 | R0 should be 10
    assert(or_reg(writable_r2, get_R0(), get_R0()));
    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(writable_r2->bits[i] == writable_r0->bits[i]);
    }
    printf("or_reg test 3 (10 | 10 = 10) passed\n");

    // test 4: test with NULL pointers
    assert(!or_reg(NULL, get_R0(), get_R1()));    // should return false
    assert(!or_reg(writable_r2, NULL, get_R1())); // should return false
    assert(!or_reg(writable_r2, get_R0(), NULL)); // should return false
    printf("or_reg test 4 (NULL pointer handling) passed\n");

    printf("All or_reg tests passed!\n");

    // --- test xor_reg ---
    printf("Starting xor_reg tests...\n");

    // test 1: basic XOR operation - 5 ^ 3 = 6
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = 5 (0000000000000101)
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 3] = '1'; // bit 13
    writable_r0->bits[REG_SIZE - 2] = '0'; // bit 14
    writable_r0->bits[REG_SIZE - 1] = '1'; // bit 15
    writable_r0->bits[REG_SIZE] = '\0';

    // set R1 = 3 (0000000000000011)
    for (int i = 0; i < REG_SIZE - 2; i++)
    {
        writable_r1->bits[i] = '0';
    }
    writable_r1->bits[REG_SIZE - 2] = '1'; // bit 14
    writable_r1->bits[REG_SIZE - 1] = '1'; // bit 15
    writable_r1->bits[REG_SIZE] = '\0';

    // R2 = R0 ^ R1 should be 6 (0000000000000110)
    assert(xor_reg(writable_r2, get_R0(), get_R1()));
    assert(writable_r2->bits[REG_SIZE - 3] == '1'); // bit 13 should be 1
    assert(writable_r2->bits[REG_SIZE - 2] == '1'); // bit 14 should be 1
    assert(writable_r2->bits[REG_SIZE - 1] == '0'); // bit 15 should be 0
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        assert(writable_r2->bits[i] == '0'); // all other bits should be 0
    }
    printf("xor_reg test 1 (5 ^ 3 = 6) passed\n");

    // test 2: XOR with zero - 15 ^ 0 = 15
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = 15 (0000000000001111)
    for (int i = 0; i < REG_SIZE - 4; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 4] = '1'; // bit 12
    writable_r0->bits[REG_SIZE - 3] = '1'; // bit 13
    writable_r0->bits[REG_SIZE - 2] = '1'; // bit 14
    writable_r0->bits[REG_SIZE - 1] = '1'; // bit 15
    writable_r0->bits[REG_SIZE] = '\0';

    // R1 stays 0 (already initialized)

    // R2 = R0 ^ R1 should be 15
    assert(xor_reg(writable_r2, get_R0(), get_R1()));
    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(writable_r2->bits[i] == writable_r0->bits[i]);
    }
    printf("xor_reg test 2 (15 ^ 0 = 15) passed\n");

    // test 3: XOR with itself - 7 ^ 7 = 0
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = 7 (0000000000000111)
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 3] = '1';
    writable_r0->bits[REG_SIZE - 2] = '1';
    writable_r0->bits[REG_SIZE - 1] = '1';
    writable_r0->bits[REG_SIZE] = '\0';

    // R2 = R0 ^ R0 should be 0
    assert(xor_reg(writable_r2, get_R0(), get_R0()));
    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(writable_r2->bits[i] == '0');
    }
    printf("xor_reg test 3 (7 ^ 7 = 0) passed\n");

    // test 4: XOR with complementary patterns
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();

    // set R0 = alternating pattern starting with 0 (0101010101010101)
    for (int i = 0; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = (i % 2 == 0) ? '0' : '1';
    }
    writable_r0->bits[REG_SIZE] = '\0';

    // set R1 = alternating pattern starting with 1 (1010101010101010)
    for (int i = 0; i < REG_SIZE; i++)
    {
        writable_r1->bits[i] = (i % 2 == 0) ? '1' : '0';
    }
    writable_r1->bits[REG_SIZE] = '\0';

    // R2 = R0 ^ R1 should be all ones
    assert(xor_reg(writable_r2, get_R0(), get_R1()));
    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(writable_r2->bits[i] == '1');
    }
    printf("xor_reg test 4 (complementary patterns) passed\n");

    // test 5: XOR symmetric property - 9 ^ 6 = 6 ^ 9
    regs_init();
    writable_r0 = (struct Register *)get_R0();
    writable_r1 = (struct Register *)get_R1();
    writable_r2 = (struct Register *)get_R2();
    struct Register *writable_r3 = (struct Register *)get_R3();

    // set R0 = 9 (0000000000001001)
    for (int i = 0; i < REG_SIZE - 4; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 4] = '1'; // bit 12
    writable_r0->bits[REG_SIZE - 3] = '0'; // bit 13
    writable_r0->bits[REG_SIZE - 2] = '0'; // bit 14
    writable_r0->bits[REG_SIZE - 1] = '1'; // bit 15
    writable_r0->bits[REG_SIZE] = '\0';

    // set R1 = 6 (0000000000000110)
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        writable_r1->bits[i] = '0';
    }
    writable_r1->bits[REG_SIZE - 3] = '1'; // bit 13
    writable_r1->bits[REG_SIZE - 2] = '1'; // bit 14
    writable_r1->bits[REG_SIZE - 1] = '0'; // bit 15
    writable_r1->bits[REG_SIZE] = '\0';

    // R2 = R0 ^ R1, R3 = R1 ^ R0 - should be equal
    assert(xor_reg(writable_r2, get_R0(), get_R1()));
    assert(xor_reg(writable_r3, get_R1(), get_R0()));
    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(writable_r2->bits[i] == writable_r3->bits[i]);
    }
    printf("xor_reg test 5 (symmetric property) passed\n");

    // test 6: test with NULL pointers
    assert(!xor_reg(NULL, get_R0(), get_R1()));    // should return false
    assert(!xor_reg(writable_r2, NULL, get_R1())); // should return false
    assert(!xor_reg(writable_r2, get_R0(), NULL)); // should return false
    printf("xor_reg test 6 (NULL pointer handling) passed\n");

    // ...existing code...

    printf("All xor_reg tests passed!\n");

    // --- test shift_reg_left ---
    printf("Starting shift_reg_left tests...\n");

    // test 1: simple left shift - shift 5 left by 1 position
    regs_init();
    writable_r0 = (struct Register *)get_R0();

    // set R0 = 5 (0000000000000101)
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 3] = '1'; // bit 13
    writable_r0->bits[REG_SIZE - 2] = '0'; // bit 14
    writable_r0->bits[REG_SIZE - 1] = '1'; // bit 15
    writable_r0->bits[REG_SIZE] = '\0';

    // shift left by 1 should give 10 (0000000000001010)
    assert(shift_reg_left(writable_r0, 1));
    assert(writable_r0->bits[REG_SIZE - 4] == '1'); // bit 12 should be 1
    assert(writable_r0->bits[REG_SIZE - 3] == '0'); // bit 13 should be 0
    assert(writable_r0->bits[REG_SIZE - 2] == '1'); // bit 14 should be 1
    assert(writable_r0->bits[REG_SIZE - 1] == '0'); // bit 15 should be 0
    for (int i = 0; i < REG_SIZE - 4; i++)
    {
        assert(writable_r0->bits[i] == '0'); // upper bits should be 0
    }
    printf("shift_reg_left test 1 (5 << 1 = 10) passed\n");

    // test 2: shift left by multiple positions
    regs_init();
    writable_r0 = (struct Register *)get_R0();

    // set R0 = 3 (0000000000000011)
    for (int i = 0; i < REG_SIZE - 2; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 2] = '1'; // bit 14
    writable_r0->bits[REG_SIZE - 1] = '1'; // bit 15
    writable_r0->bits[REG_SIZE] = '\0';

    // shift left by 3 should give 24 (0000000000011000)
    assert(shift_reg_left(writable_r0, 3));
    assert(writable_r0->bits[REG_SIZE - 5] == '1'); // bit 10 should be 1
    assert(writable_r0->bits[REG_SIZE - 4] == '1'); // bit 11 should be 1
    for (int i = 0; i < REG_SIZE - 5; i++)
    {
        assert(writable_r0->bits[i] == '0'); // lower bits should be 0
    }
    for (int i = REG_SIZE - 1; i > REG_SIZE - 4; --i)
    {
        assert(writable_r0->bits[i] == '0'); // upper bits should be 0
    }
    printf("shift_reg_left test 2 (3 << 3 = 24) passed\n");

    // test 3: shift left by 0 (should remain unchanged)
    regs_init();
    writable_r0 = (struct Register *)get_R0();

    // set R0 = 7 (0000000000000111)
    for (int i = 0; i < REG_SIZE - 3; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 3] = '1';
    writable_r0->bits[REG_SIZE - 2] = '1';
    writable_r0->bits[REG_SIZE - 1] = '1';
    writable_r0->bits[REG_SIZE] = '\0';

    // Create a copy to compare
    struct Register original = *writable_r0;

    // shift left by 0 should not change anything
    assert(shift_reg_left(writable_r0, 0));
    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(writable_r0->bits[i] == original.bits[i]);
    }
    printf("shift_reg_left test 3 (7 << 0 = 7) passed\n");

    // test 4: shift that causes overflow (bits lost)
    regs_init();
    writable_r0 = (struct Register *)get_R0();

    // set R0 = pattern that will lose bits (1100000000000001)
    writable_r0->bits[0] = '1'; // MSB
    writable_r0->bits[1] = '1';
    for (int i = 2; i < REG_SIZE - 1; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 1] = '1'; // LSB
    writable_r0->bits[REG_SIZE] = '\0';

    // shift left by 2 - should lose the two MSBs
    assert(shift_reg_left(writable_r0, 2));
    assert(writable_r0->bits[0] == '0');            // MSB should now be 0
    assert(writable_r0->bits[1] == '0');            // second bit should be 0
    assert(writable_r0->bits[REG_SIZE - 3] == '1'); // bit that was LSB
    assert(writable_r0->bits[REG_SIZE - 2] == '0'); // new bit
    assert(writable_r0->bits[REG_SIZE - 1] == '0'); // new bit
    printf("shift_reg_left test 4 (overflow handling) passed\n");

    // test 5: invalid shift amounts
    assert(!shift_reg_left(writable_r0, -1));       // negative amount
    assert(!shift_reg_left(writable_r0, REG_SIZE)); // amount too large
    assert(!shift_reg_left(NULL, 1));               // NULL pointer
    printf("shift_reg_left test 5 (invalid inputs) passed\n");

    printf("All shift_reg_left tests passed!\n");

    // --- test shift_reg_right ---
    printf("Starting shift_reg_right tests...\n");

    // test 1: simple right shift - shift 10 right by 1 position
    regs_init();
    writable_r0 = (struct Register *)get_R0();

    // set R0 = 10 (0000000000001010)
    for (int i = 0; i < REG_SIZE - 4; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 4] = '1'; // bit 12
    writable_r0->bits[REG_SIZE - 3] = '0'; // bit 13
    writable_r0->bits[REG_SIZE - 2] = '1'; // bit 14
    writable_r0->bits[REG_SIZE - 1] = '0'; // bit 15
    writable_r0->bits[REG_SIZE] = '\0';

    // shift right by 1 should give 5 (0000000000000101)
    assert(shift_reg_right(writable_r0, 1));
    assert(writable_r0->bits[0] == '0');            // MSB should be 0
    assert(writable_r0->bits[REG_SIZE - 3] == '1'); // bit 13 should be 1
    assert(writable_r0->bits[REG_SIZE - 2] == '0'); // bit 14 should be 0
    assert(writable_r0->bits[REG_SIZE - 1] == '1'); // bit 15 should be 1
    printf("shift_reg_right test 1 (10 >> 1 = 5) passed\n");

    // test 2: shift right by multiple positions
    regs_init();
    writable_r0 = (struct Register *)get_R0();

    // set R0 = 24 (0000000000011000)
    for (int i = 0; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 5] = '1'; // bit 10
    writable_r0->bits[REG_SIZE - 4] = '1'; // bit 11
    writable_r0->bits[REG_SIZE] = '\0';

    // shift right by 3 should give 3 (0000000000000011)
    assert(shift_reg_right(writable_r0, 3));
    assert(writable_r0->bits[0] == '0');            // new MSB should be 0
    assert(writable_r0->bits[1] == '0');            // new bit should be 0
    assert(writable_r0->bits[2] == '0');            // new bit should be 0
    assert(writable_r0->bits[REG_SIZE - 2] == '1'); // bit 14 should be 1
    assert(writable_r0->bits[REG_SIZE - 1] == '1'); // bit 15 should be 1
    printf("shift_reg_right test 2 (24 >> 3 = 3) passed\n");

    // test 3: shift right by 0 (should remain unchanged)
    regs_init();
    writable_r0 = (struct Register *)get_R0();

    // set R0 = 15 (0000000000001111)
    for (int i = 0; i < REG_SIZE - 4; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 4] = '1';
    writable_r0->bits[REG_SIZE - 3] = '1';
    writable_r0->bits[REG_SIZE - 2] = '1';
    writable_r0->bits[REG_SIZE - 1] = '1';
    writable_r0->bits[REG_SIZE] = '\0';

    // Create a copy to compare
    original = *writable_r0;

    // shift right by 0 should not change anything
    assert(shift_reg_right(writable_r0, 0));
    for (int i = 0; i < REG_SIZE; i++)
    {
        assert(writable_r0->bits[i] == original.bits[i]);
    }
    printf("shift_reg_right test 3 (15 >> 0 = 15) passed\n");

    // test 4: shift that loses LSBs
    regs_init();
    writable_r0 = (struct Register *)get_R0();

    // set R0 = pattern with LSBs that will be lost (0000000000001111)
    for (int i = 0; i < REG_SIZE - 4; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE - 4] = '1';
    writable_r0->bits[REG_SIZE - 3] = '1';
    writable_r0->bits[REG_SIZE - 2] = '1';
    writable_r0->bits[REG_SIZE - 1] = '1';
    writable_r0->bits[REG_SIZE] = '\0';

    // shift right by 2 should give 3 (0000000000000011)
    assert(shift_reg_right(writable_r0, 2));
    assert(writable_r0->bits[0] == '0');            // new MSB
    assert(writable_r0->bits[1] == '0');            // new bit
    assert(writable_r0->bits[REG_SIZE - 2] == '1'); // remaining bit
    assert(writable_r0->bits[REG_SIZE - 1] == '1'); // remaining bit
    printf("shift_reg_right test 4 (bits lost) passed\n");

    // test 5: shift with negative number (arithmetic vs logical shift)
    regs_init();
    writable_r0 = (struct Register *)get_R0();

    // set R0 = -2 (1111111111111110)
    writable_r0->bits[0] = '1'; // sign bit
    for (int i = 1; i < REG_SIZE - 1; i++)
    {
        writable_r0->bits[i] = '1';
    }
    writable_r0->bits[REG_SIZE - 1] = '0'; // LSB
    writable_r0->bits[REG_SIZE] = '\0';

    // logical right shift by 1 should give large positive (0111111111111111)
    assert(shift_reg_right(writable_r0, 1));
    assert(writable_r0->bits[0] == '0'); // MSB should be 0 (logical shift)
    for (int i = 1; i < REG_SIZE; i++)
    {
        assert(writable_r0->bits[i] == '1'); // all other bits should be 1
    }
    printf("shift_reg_right test 5 (logical shift of negative) passed\n");

    // test 6: invalid shift amounts
    assert(!shift_reg_right(writable_r0, -1));       // negative amount
    assert(!shift_reg_right(writable_r0, REG_SIZE)); // amount too large
    assert(!shift_reg_right(NULL, 1));               // NULL pointer
    printf("shift_reg_right test 6 (invalid inputs) passed\n");

    // ...existing code...

    printf("All shift_reg_right tests passed!\n");

    // --- test get_reg_hex ---
    printf("Starting get_reg_hex tests...\n");

    // test 1: hex conversion of zero
    regs_init();
    const char *hex_result = get_reg_hex(get_R0());
    assert(strcmp(hex_result, "0x0000") == 0);
    printf("get_reg_hex test 1 (0 = 0x0000) passed\n");

    // test 2: hex conversion of small positive number
    writable_r0 = (struct Register *)get_R0();
    // set R0 = 15 (0000000000001111)
    for (int i = 0; i < REG_SIZE - 4; i++)
    {
        writable_r0->bits[i] = '0';
    }
    for (int i = REG_SIZE - 4; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = '1';
    }
    writable_r0->bits[REG_SIZE] = '\0';

    hex_result = get_reg_hex(get_R0());
    assert(strcmp(hex_result, "0x000F") == 0);
    printf("get_reg_hex test 2 (15 = 0x000F) passed\n");

    // test 3: hex conversion with mixed digits and letters
    writable_r0 = (struct Register *)get_R0();
    // set R0 = 0x1A2F (0001101000101111)
    const char *binary_1A2F = "0001101000101111";
    for (int i = 0; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = binary_1A2F[i];
    }
    writable_r0->bits[REG_SIZE] = '\0';

    hex_result = get_reg_hex(get_R0());
    assert(strcmp(hex_result, "0x1A2F") == 0);
    printf("get_reg_hex test 3 (0x1A2F) passed\n");

    // test 4: hex conversion of maximum positive value
    writable_r0 = (struct Register *)get_R0();
    // set R0 = 0x7FFF (0111111111111111)
    writable_r0->bits[0] = '0';
    for (int i = 1; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = '1';
    }
    writable_r0->bits[REG_SIZE] = '\0';

    hex_result = get_reg_hex(get_R0());
    assert(strcmp(hex_result, "0x7FFF") == 0);
    printf("get_reg_hex test 4 (0x7FFF) passed\n");

    // test 5: hex conversion of negative number
    writable_r0 = (struct Register *)get_R0();
    // set R0 = -1 (1111111111111111)
    for (int i = 0; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = '1';
    }
    writable_r0->bits[REG_SIZE] = '\0';

    hex_result = get_reg_hex(get_R0());
    assert(strcmp(hex_result, "0xFFFF") == 0);
    printf("get_reg_hex test 5 (0xFFFF) passed\n");

    // test 6: test with NULL pointer
    hex_result = get_reg_hex(NULL);
    assert(strcmp(hex_result, "") == 0);
    printf("get_reg_hex test 6 (NULL handling) passed\n");

    printf("All get_reg_hex tests passed!\n");

    // --- test get_reg_dec ---
    printf("Starting get_reg_dec tests...\n");

    // test 1: decimal conversion of zero
    regs_init();
    const char *dec_result = get_reg_dec(get_R0());
    assert(strcmp(dec_result, "0") == 0);
    printf("get_reg_dec test 1 (0) passed\n");

    // test 2: decimal conversion of small positive number
    writable_r0 = (struct Register *)get_R0();
    // set R0 = 15 (0000000000001111)
    for (int i = 0; i < REG_SIZE - 4; i++)
    {
        writable_r0->bits[i] = '0';
    }
    for (int i = REG_SIZE - 4; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = '1';
    }
    writable_r0->bits[REG_SIZE] = '\0';

    dec_result = get_reg_dec(get_R0());
    assert(strcmp(dec_result, "15") == 0);
    printf("get_reg_dec test 2 (15) passed\n");

    // test 3: decimal conversion of larger positive number
    writable_r0 = (struct Register *)get_R0();
    // set R0 = 1000 (0000001111101000)
    const char *binary_1000 = "0000001111101000";
    for (int i = 0; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = binary_1000[i];
    }
    writable_r0->bits[REG_SIZE] = '\0';

    dec_result = get_reg_dec(get_R0());
    assert(strcmp(dec_result, "1000") == 0);
    printf("get_reg_dec test 3 (1000) passed\n");

    // test 4: decimal conversion of maximum positive value
    writable_r0 = (struct Register *)get_R0();
    // set R0 = 32767 (0111111111111111)
    writable_r0->bits[0] = '0';
    for (int i = 1; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = '1';
    }
    writable_r0->bits[REG_SIZE] = '\0';

    dec_result = get_reg_dec(get_R0());
    assert(strcmp(dec_result, "32767") == 0);
    printf("get_reg_dec test 4 (32767) passed\n");

    // test 5: decimal conversion of -1
    writable_r0 = (struct Register *)get_R0();
    // set R0 = -1 (1111111111111111)
    for (int i = 0; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = '1';
    }
    writable_r0->bits[REG_SIZE] = '\0';

    dec_result = get_reg_dec(get_R0());
    assert(strcmp(dec_result, "-1") == 0);
    printf("get_reg_dec test 5 (-1) passed\n");

    // test 6: decimal conversion of -2
    writable_r0 = (struct Register *)get_R0();
    // set R0 = -2 (1111111111111110)
    writable_r0->bits[0] = '1';
    for (int i = 1; i < REG_SIZE - 1; i++)
    {
        writable_r0->bits[i] = '1';
    }
    writable_r0->bits[REG_SIZE - 1] = '0';
    writable_r0->bits[REG_SIZE] = '\0';

    dec_result = get_reg_dec(get_R0());
    assert(strcmp(dec_result, "-2") == 0);
    printf("get_reg_dec test 6 (-2) passed\n");

    // test 7: decimal conversion of minimum negative value
    writable_r0 = (struct Register *)get_R0();
    // set R0 = -32768 (1000000000000000)
    writable_r0->bits[0] = '1';
    for (int i = 1; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = '0';
    }
    writable_r0->bits[REG_SIZE] = '\0';

    dec_result = get_reg_dec(get_R0());
    assert(strcmp(dec_result, "-32768") == 0);
    printf("get_reg_dec test 7 (-32768) passed\n");

    // test 8: decimal conversion of -100
    writable_r0 = (struct Register *)get_R0();
    // set R0 = -100 (1111111110011100)
    const char *binary_neg100 = "1111111110011100";
    for (int i = 0; i < REG_SIZE; i++)
    {
        writable_r0->bits[i] = binary_neg100[i];
    }
    writable_r0->bits[REG_SIZE] = '\0';

    dec_result = get_reg_dec(get_R0());
    assert(strcmp(dec_result, "-100") == 0);
    printf("get_reg_dec test 8 (-100) passed\n");

    // test 9: test with NULL pointer
    dec_result = get_reg_dec(NULL);
    assert(strcmp(dec_result, "") == 0);
    printf("get_reg_dec test 9 (NULL handling) passed\n");

    printf("All get_reg_dec tests passed!\n");

    printf("All register tests passed!\n");

    return 0;
}