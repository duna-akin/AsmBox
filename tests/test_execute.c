// by duna-akin on 10/12/2025

#include <assert.h>
#include <stdio.h>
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
}