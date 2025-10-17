// by duna-akin on 10/15/2025

#include "../include/fetch_decode.h"

struct Register *parse_register(const char *reg_name)
{
    if (strcmp(reg_name, "R0") == 0)
    {
        return get_R0();
    }
    else if (strcmp(reg_name, "R1") == 0)
    {
        return get_R1();
    }
    else if (strcmp(reg_name, "R2") == 0)
    {
        return get_R2();
    }
    else if (strcmp(reg_name, "R3") == 0)
    {
        return get_R3();
    }
    else if (strcmp(reg_name, "AC") == 0)
    {
        return get_AC();
    }

    return NULL;
}