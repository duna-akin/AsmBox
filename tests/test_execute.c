// by duna-akin on 10/15/2025

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../include/execute.h"
#include "../include/registers.h"

int main()
{
    printf("Starting execute tests...\n");

    // --- test display function ---
    printf("\n=== Testing display() function ===\n");

    // test 1: display with all registers initialized to zero
    printf("\nTest 1: All registers initialized to zero\n");
    regs_init();
    display();

    // --- test clear function ---
    printf("\n=== Testing clear() function ===\n");

    // test 2: clear function resets all registers
    printf("\nTest 2: Clear function resets registers\n");

    // modify some registers
    load((struct Register *)get_R0(), 42);
    load((struct Register *)get_R1(), -15);
    clear();

    // verify all registers are zero
    assert(strcmp(get_R0()->bits, "0000000000000000") == 0);
    assert(strcmp(get_R1()->bits, "0000000000000000") == 0);
    assert(strcmp(get_R2()->bits, "0000000000000000") == 0);
    assert(strcmp(get_R3()->bits, "0000000000000000") == 0);
    assert(strcmp(get_AC()->bits, "0000000000000000") == 0);
    assert(get_overflow() == '0');
    printf("Clear function works correctly\n");

    // --- test load function ---
    printf("\n=== Testing load() function ===\n");

    // test 3: load positive number
    printf("\nTest 3: Load positive number (42)\n");
    regs_init();
    assert(load((struct Register *)get_R0(), 42) == true);
    assert(strcmp(get_R0()->bits, "0000000000101010") == 0);
    printf("Loading 42: %s\n", get_R0()->bits);

    // test 4: load negative number
    printf("\nTest 4: Load negative number (-5)\n");
    assert(load((struct Register *)get_R1(), -5) == true);
    assert(strcmp(get_R1()->bits, "1111111111111011") == 0);
    printf("Loading -5: %s\n", get_R1()->bits);

    // test 5: load zero
    printf("\nTest 5: Load zero\n");
    assert(load((struct Register *)get_R2(), 0) == true);
    assert(strcmp(get_R2()->bits, "0000000000000000") == 0);
    printf("Loading 0: %s\n", get_R2()->bits);

    // test 6: load to AC should fail
    printf("\nTest 6: Load to AC should fail\n");
    assert(load((struct Register *)get_AC(), 10) == false);
    printf("Loading to AC correctly fails\n");

    // test 7: load with null pointer should fail
    printf("\nTest 7: Load with null pointer should fail\n");
    assert(load(NULL, 10) == false);
    printf("Loading to NULL correctly fails\n");

    // --- test mov function ---
    printf("\n=== Testing mov() function ===\n");

    // test 8: move from R0 to R2
    printf("\nTest 8: Move from R0 to R2\n");
    regs_init();
    load((struct Register *)get_R0(), 100);
    assert(mov((struct Register *)get_R2(), get_R0()) == true);
    assert(strcmp(get_R2()->bits, get_R0()->bits) == 0);
    printf("Move R0 to R2: %s\n", get_R2()->bits);

    // test 9: move to AC should fail
    printf("\nTest 9: Move to AC should fail\n");
    assert(mov((struct Register *)get_AC(), get_R0()) == false);
    printf("Moving to AC correctly fails\n");

    // test 10: move with null pointers should fail
    printf("\nTest 10: Move with null pointers should fail\n");
    assert(mov(NULL, get_R0()) == false);
    assert(mov((struct Register *)get_R1(), NULL) == false);
    printf("Moving with NULL correctly fails\n");

    // --- test mova function ---
    printf("\n=== Testing mova() function ===\n");

    // test 11: move from AC to register
    printf("\nTest 11: Move from AC to R3\n");
    regs_init();
    load((struct Register *)get_R0(), 25);
    add(get_R0(), get_R0()); // AC = 25 + 25 = 50
    assert(mova((struct Register *)get_R3()) == true);
    assert(strcmp(get_R3()->bits, "0000000000110010") == 0); // 50 in binary
    printf("Move AC to R3: %s\n", get_R3()->bits);

    // test 12: mova to AC should fail
    printf("\nTest 12: Mova to AC should fail\n");
    assert(mova((struct Register *)get_AC()) == false);
    printf("Mova to AC correctly fails\n");

    // test 13: mova with null pointer should fail
    printf("\nTest 13: Mova with null pointer should fail\n");
    assert(mova(NULL) == false);
    printf("Mova with NULL correctly fails\n");

    // --- test add function ---
    printf("\n=== Testing add() function ===\n");

    // test 14: add two positive numbers
    printf("\nTest 14: Add two positive numbers (10 + 5)\n");
    regs_init();
    load((struct Register *)get_R0(), 10);
    load((struct Register *)get_R1(), 5);
    assert(add(get_R0(), get_R1()) == true);
    assert(strcmp(get_AC()->bits, "0000000000001111") == 0); // 15 in binary
    printf("Add 10 + 5 = 15: %s\n", get_AC()->bits);

    // test 15: add positive and negative numbers
    printf("\nTest 15: Add positive and negative (10 + (-3))\n");
    regs_init();
    load((struct Register *)get_R0(), 10);
    load((struct Register *)get_R1(), -3);
    assert(add(get_R0(), get_R1()) == true);
    assert(strcmp(get_AC()->bits, "0000000000000111") == 0); // 7 in binary
    printf("Add 10 + (-3) = 7: %s\n", get_AC()->bits);

    // test 16: add with null pointers should fail
    printf("\nTest 16: Add with null pointers should fail\n");
    assert(add(NULL, get_R1()) == false);
    assert(add(get_R0(), NULL) == false);
    printf("Add with NULL correctly fails\n");

    // --- comprehensive display test ---
    printf("\n=== Final Display Test ===\n");
    printf("\nLoading different values into registers:\n");
    regs_init();
    load((struct Register *)get_R0(), 255);
    load((struct Register *)get_R1(), -1);
    load((struct Register *)get_R2(), 0);
    load((struct Register *)get_R3(), 42);
    add(get_R0(), get_R3()); // AC = 255 + 42 = 297

    display();

    // --- test sub function ---
    printf("\n=== Testing sub() function ===\n");

    // test 17: subtract two positive numbers
    printf("\nTest 17: Subtract two positive numbers (10 - 3)\n");
    regs_init();
    load((struct Register *)get_R0(), 10);
    load((struct Register *)get_R1(), 3);
    assert(sub(get_R0(), get_R1()) == true);
    assert(strcmp(get_AC()->bits, "0000000000000111") == 0); // 7 in binary
    printf("Sub 10 - 3 = 7: %s\n", get_AC()->bits);

    // test 18: subtract with negative result
    printf("\nTest 18: Subtract with negative result (5 - 8)\n");
    regs_init();
    load((struct Register *)get_R0(), 5);
    load((struct Register *)get_R1(), 8);
    assert(sub(get_R0(), get_R1()) == true);
    assert(strcmp(get_AC()->bits, "1111111111111101") == 0); // -3 in binary
    printf("Sub 5 - 8 = -3: %s\n", get_AC()->bits);

    // test 19: sub with null pointers should fail
    printf("\nTest 19: Sub with null pointers should fail\n");
    assert(sub(NULL, get_R1()) == false);
    assert(sub(get_R0(), NULL) == false);
    printf("Sub with NULL correctly fails\n");

    // --- test and_op function ---
    printf("\n=== Testing and_op() function ===\n");

    // test 20: bitwise AND operation
    printf("\nTest 20: Bitwise AND (15 & 7)\n");
    regs_init();
    load((struct Register *)get_R0(), 15); // 1111
    load((struct Register *)get_R1(), 7);  // 0111
    assert(and_op(get_R0(), get_R1()) == true);
    assert(strcmp(get_AC()->bits, "0000000000000111") == 0); // 7 in binary
    printf("AND 15 & 7 = 7: %s\n", get_AC()->bits);

    // test 21: and_op with null pointers should fail
    printf("\nTest 21: AND with null pointers should fail\n");
    assert(and_op(NULL, get_R1()) == false);
    assert(and_op(get_R0(), NULL) == false);
    printf("AND with NULL correctly fails\n");

    // --- test or_op function ---
    printf("\n=== Testing or_op() function ===\n");

    // test 22: bitwise OR operation
    printf("\nTest 22: Bitwise OR (8 | 4)\n");
    regs_init();
    load((struct Register *)get_R0(), 8); // 1000
    load((struct Register *)get_R1(), 4); // 0100
    assert(or_op(get_R0(), get_R1()) == true);
    assert(strcmp(get_AC()->bits, "0000000000001100") == 0); // 12 in binary
    printf("OR 8 | 4 = 12: %s\n", get_AC()->bits);

    // test 23: or_op with null pointers should fail
    printf("\nTest 23: OR with null pointers should fail\n");
    assert(or_op(NULL, get_R1()) == false);
    assert(or_op(get_R0(), NULL) == false);
    printf("OR with NULL correctly fails\n");

    // --- test xor_op function ---
    printf("\n=== Testing xor_op() function ===\n");

    // test 24: bitwise XOR operation
    printf("\nTest 24: Bitwise XOR (15 ^ 9)\n");
    regs_init();
    load((struct Register *)get_R0(), 15); // 1111
    load((struct Register *)get_R1(), 9);  // 1001
    assert(xor_op(get_R0(), get_R1()) == true);
    assert(strcmp(get_AC()->bits, "0000000000000110") == 0); // 6 in binary
    printf("XOR 15 ^ 9 = 6: %s\n", get_AC()->bits);

    // test 25: xor_op with null pointers should fail
    printf("\nTest 25: XOR with null pointers should fail\n");
    assert(xor_op(NULL, get_R1()) == false);
    assert(xor_op(get_R0(), NULL) == false);
    printf("XOR with NULL correctly fails\n");

    // --- test neg function ---
    printf("\n=== Testing neg() function ===\n");

    // test 26: negate positive number
    printf("\nTest 26: Negate positive number (5)\n");
    regs_init();
    load((struct Register *)get_R0(), 5);
    assert(neg((struct Register *)get_R0()) == true);
    assert(strcmp(get_R0()->bits, "1111111111111011") == 0); // -5 in binary
    printf("Neg 5 = -5: %s\n", get_R0()->bits);

    // test 27: negate negative number
    printf("\nTest 27: Negate negative number (-3)\n");
    regs_init();
    load((struct Register *)get_R1(), -3);
    assert(neg((struct Register *)get_R1()) == true);
    assert(strcmp(get_R1()->bits, "0000000000000011") == 0); // 3 in binary
    printf("Neg -3 = 3: %s\n", get_R1()->bits);

    // test 28: neg with null pointer should fail
    printf("\nTest 28: Neg with null pointer should fail\n");
    assert(neg(NULL) == false);
    printf("Neg with NULL correctly fails\n");

    // --- test shl function ---
    printf("\n=== Testing shl() function ===\n");

    // test 29: shift left by 2
    printf("\nTest 29: Shift left by 2 (5 << 2)\n");
    regs_init();
    load((struct Register *)get_R0(), 5); // 101
    assert(shl((struct Register *)get_R0(), 2) == true);
    assert(strcmp(get_R0()->bits, "0000000000010100") == 0); // 20 in binary
    printf("SHL 5 << 2 = 20: %s\n", get_R0()->bits);

    // test 30: shl with invalid shift should fail
    printf("\nTest 30: SHL with invalid shift should fail\n");
    assert(shl((struct Register *)get_R0(), -1) == false);
    assert(shl((struct Register *)get_R0(), 16) == false);
    printf("SHL with invalid shift correctly fails\n");

    // --- test shr function ---
    printf("\n=== Testing shr() function ===\n");

    // test 31: shift right by 2
    printf("\nTest 31: Shift right by 2 (20 >> 2)\n");
    regs_init();
    load((struct Register *)get_R0(), 20); // 10100
    assert(shr((struct Register *)get_R0(), 2) == true);
    assert(strcmp(get_R0()->bits, "0000000000000101") == 0); // 5 in binary
    printf("SHR 20 >> 2 = 5: %s\n", get_R0()->bits);

    // test 32: shr with invalid shift should fail
    printf("\nTest 32: SHR with invalid shift should fail\n");
    assert(shr((struct Register *)get_R0(), -1) == false);
    assert(shr((struct Register *)get_R0(), 16) == false);
    printf("SHR with invalid shift correctly fails\n");

    // --- test halt function ---
    printf("\n=== Testing halt() function ===\n");
    printf("\nTest 33: Halt function (commented out to avoid program termination)\n");
    // halt(); // Commented out since it would terminate the program
    printf("Halt function exists and would terminate program\n");

    printf("\nAll execute function tests passed!\n");
    return 0;
}