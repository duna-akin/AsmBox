#include <stdio.h>
#include "include/registers.h"
#include "include/fetch_decode.h"

int main(void)
{
    // initialize the registers
    regs_init();

    printf("16-bit Register Calculator\n");
    printf("Available commands: load, mov, mova, add, sub, and, or, xor, neg, shl, shr, display, clear, halt\n");

    // start the interactive command loop
    command_loop();

    return 0;
}