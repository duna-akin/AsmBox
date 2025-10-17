// by duna-akin on 10/15/2025

#include "../include/fetch_decode.h"

const struct Register *parse_register(const char *reg_name)
{
    if (!reg_name)
    {
        return NULL;
    }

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

bool parse_immediate(const char *value_str, int *result)
{
    if (!value_str || !result || *value_str == '\0')
    {
        return false;
    }

    char *endptr;
    long parsed_value;

    if (value_str[0] == '0' && (value_str[1] == 'x' || value_str[1] == 'X'))
    {
        parsed_value = strtol(value_str, &endptr, 16);
    }
    else
    {
        parsed_value = strtol(value_str, &endptr, 10);
    }

    while (isspace(*endptr))
    {
        endptr++;
    }

    if (*endptr != '\0')
    {
        return false;
    }

    *result = (int)parsed_value;
    return true;
}

const char *skip_whitespace(const char *str)
{
    if (!str)
    {
        return NULL;
    }

    while (isspace(*str))
    {
        str++;
    }

    return str;
}