// by duna-akin on 10/17/2025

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

bool get_next_token(const char **input, char *token, int max_len)
{
    if (!input || !*input || !token || max_len <= 0)
    {
        return false;
    }

    // skip leading whitespace
    *input = skip_whitespace(*input);

    // check if we've reached end of string
    if (**input == '\0')
    {
        return false;
    }

    int i = 0;
    // copy characters until whitespace or end of string
    while (**input != '\0' && !isspace(**input) && i < max_len - 1)
    {
        token[i] = **input;
        (*input)++;
        i++;
    }

    // null terminate the token
    token[i] = '\0';

    // return true if we extracted at least one character
    return i > 0;
}

bool parse_and_execute(const char *input)
{
    if (!input)
    {
        return false;
    }

    char cmd[64], arg1[64], arg2[64];
    const char *ptr = input;

    // get command
    if (!get_next_token(&ptr, cmd, 64))
    {
        return false;
    }

    // handle commands
    if (strcmp(cmd, "display") == 0)
    {
        display();
        return true;
    }
    else if (strcmp(cmd, "halt") == 0)
    {
        halt();
        return true; // won't reach here
    }
    else if (strcmp(cmd, "clear") == 0)
    {
        clear();
        return true;
    }
    else if (strcmp(cmd, "load") == 0)
    {
        // load R1 123
        if (!get_next_token(&ptr, arg1, 64) || !get_next_token(&ptr, arg2, 64))
        {
            printf("Error: load requires register and value\n");
            return false;
        }

        struct Register *reg = (struct Register *)parse_register(arg1);
        int value;

        if (!reg || !parse_immediate(arg2, &value))
        {
            printf("Error: invalid register or value\n");
            return false;
        }

        return load(reg, value);
    }
    else if (strcmp(cmd, "mova") == 0)
    {
        // mova R1
        if (!get_next_token(&ptr, arg1, 64))
        {
            printf("Error: mova requires register\n");
            return false;
        }

        struct Register *reg = (struct Register *)parse_register(arg1);
        if (!reg)
        {
            printf("Error: invalid register\n");
            return false;
        }

        return mova(reg);
    }
    else if (strcmp(cmd, "mov") == 0)
    {
        // mov R1 R2
        if (!get_next_token(&ptr, arg1, 64) || !get_next_token(&ptr, arg2, 64))
        {
            printf("Error: mov requires two registers\n");
            return false;
        }

        struct Register *dest = (struct Register *)parse_register(arg1);
        const struct Register *src = parse_register(arg2);

        if (!dest || !src)
        {
            printf("Error: invalid registers\n");
            return false;
        }

        return mov(dest, src);
    }
    else if (strcmp(cmd, "add") == 0)
    {
        // add R1 R2
        if (!get_next_token(&ptr, arg1, 64) || !get_next_token(&ptr, arg2, 64))
        {
            printf("Error: add requires two registers\n");
            return false;
        }

        const struct Register *src1 = parse_register(arg1);
        const struct Register *src2 = parse_register(arg2);

        if (!src1 || !src2)
        {
            printf("Error: invalid registers\n");
            return false;
        }

        return add(src1, src2);
    }
    else if (strcmp(cmd, "help") == 0)
    {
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
        return true;
    }
    else
    {
        printf("Error: unknown command '%s'\n", cmd);
        return false;
    }
}

void command_loop(void)
{
    char input[256];

    while (1)
    {
        printf("> ");

        if (!fgets(input, sizeof(input), stdin))
        {
            break;
        }

        // remove newline if present
        char *newline = strchr(input, '\n');
        if (newline)
        {
            *newline = '\0';
        }

        // skip empty lines
        if (strlen(input) == 0)
        {
            continue;
        }

        parse_and_execute(input);
    }
}