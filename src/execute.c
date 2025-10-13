// by duna-akin on 10/12/2025

#include "../include/execute.h"
#include "../include/registers.h"

#include <stdio.h>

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