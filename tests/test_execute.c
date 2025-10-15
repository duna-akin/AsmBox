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

    printf("\nAll execute function tests passed!\n");
    return 0;
}