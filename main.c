#include <stdio.h>
#include "include/registers.h"
#include "include/fetch_decode.h"

int main(void)
{
    // initialize the registers
    regs_init();

    printf("16-bit Register Calculator\n");
    printf("==================================================================================\n");
    printf("Available registers: R0, R1, R2, R3, AC\n\n");

    printf("Available commands:\n");
    printf("  help                - View available commands\n");
    printf("  load <reg> <value>  - Load immediate value into register\n");
    printf("  mov <dest> <src>    - Copy value from src register to dest register\n");
    printf("  mova <reg>          - Move AC (accumulator) value to register\n");
    printf("  add <reg1> <reg2>   - Add reg1 + reg2, store result in AC\n");
    printf("  sub <reg1> <reg2>   - Subtract reg1 - reg2, store result in AC\n");
    printf("  and <reg1> <reg2>   - Bitwise AND reg1 & reg2, store result in AC\n");
    printf("  or <reg1> <reg2>    - Bitwise OR reg1 | reg2, store result in AC\n");
    printf("  xor <reg1> <reg2>   - Bitwise XOR reg1 ^ reg2, store result in AC\n");
    printf("  neg <reg>           - Two's complement negation of register\n");
    printf("  shl <reg> <amount>  - Shift register left by amount bits\n");
    printf("  shr <reg> <amount>  - Shift register right by amount bits\n");
    printf("  display             - Show all register values (binary, hex, decimal)\n");
    printf("  clear               - Reset all registers to zero\n");
    printf("  halt                - Exit the program\n\n");

    printf("Note: AC cannot be used as destination for load, mov, or mova\n");
    printf("==================================================================================\n\n");

    // start the interactive command loop
    command_loop();

    return 0;
}