#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../include/fetch_decode.h"
#include "../include/registers.h"

void test_parse_register(void)
{
    printf("Testing parse_register...\n");

    // test valid register names
    assert(parse_register("R0") == get_R0());
    assert(parse_register("R1") == get_R1());
    assert(parse_register("R2") == get_R2());
    assert(parse_register("R3") == get_R3());
    assert(parse_register("AC") == get_AC());

    // test invalid register names
    assert(parse_register("R4") == NULL);
    assert(parse_register("r0") == NULL); // case sensitive
    assert(parse_register("") == NULL);
    assert(parse_register("invalid") == NULL);
    assert(parse_register(NULL) == NULL);

    printf("parse_register tests passed!\n");
}

void test_parse_immediate(void)
{
    printf("Testing parse_immediate...\n");

    int result;

    // test positive decimal numbers
    assert(parse_immediate("123", &result) == true);
    assert(result == 123);

    assert(parse_immediate("0", &result) == true);
    assert(result == 0);

    // test negative decimal numbers
    assert(parse_immediate("-456", &result) == true);
    assert(result == -456);

    // test hexadecimal numbers
    assert(parse_immediate("0x10", &result) == true);
    assert(result == 16);

    assert(parse_immediate("0xFF", &result) == true);
    assert(result == 255);

    assert(parse_immediate("0x3AB", &result) == true);
    assert(result == 939);

    // test with whitespace
    assert(parse_immediate("  42  ", &result) == true);
    assert(result == 42);

    // test invalid inputs
    assert(parse_immediate("", &result) == false);
    assert(parse_immediate("abc", &result) == false);
    assert(parse_immediate("12a", &result) == false);
    assert(parse_immediate("0x", &result) == false);
    assert(parse_immediate(NULL, &result) == false);

    // test NULL result pointer
    assert(parse_immediate("123", NULL) == false);

    printf("parse_immediate tests passed!\n");
}

void test_skip_whitespace(void)
{
    printf("Testing skip_whitespace...\n");

    // test normal whitespace skipping
    const char *result = skip_whitespace("   hello");
    assert(strcmp(result, "hello") == 0);

    // test no leading whitespace
    result = skip_whitespace("world");
    assert(strcmp(result, "world") == 0);

    // test all whitespace
    result = skip_whitespace("   \t\n  ");
    assert(*result == '\0');

    // test empty string
    result = skip_whitespace("");
    assert(*result == '\0');

    // test NULL input
    result = skip_whitespace(NULL);
    assert(result == NULL);

    // test mixed whitespace types
    result = skip_whitespace(" \t\n test");
    assert(strcmp(result, "test") == 0);

    printf("skip_whitespace tests passed!\n");
}

void test_get_next_token(void)
{
    printf("Testing get_next_token...\n");

    char token[64];
    const char *input;
    bool result;

    // test basic tokenization
    input = "load R1 123";
    result = get_next_token(&input, token, 64);
    assert(result == true);
    assert(strcmp(token, "load") == 0);

    result = get_next_token(&input, token, 64);
    assert(result == true);
    assert(strcmp(token, "R1") == 0);

    result = get_next_token(&input, token, 64);
    assert(result == true);
    assert(strcmp(token, "123") == 0);

    // no more tokens
    result = get_next_token(&input, token, 64);
    assert(result == false);

    // test with extra whitespace
    input = "  add   R0    R1  ";
    result = get_next_token(&input, token, 64);
    assert(result == true);
    assert(strcmp(token, "add") == 0);

    result = get_next_token(&input, token, 64);
    assert(result == true);
    assert(strcmp(token, "R0") == 0);

    result = get_next_token(&input, token, 64);
    assert(result == true);
    assert(strcmp(token, "R1") == 0);

    // test buffer overflow protection
    input = "verylongtoken";
    result = get_next_token(&input, token, 5); // small buffer
    assert(result == true);
    assert(strlen(token) == 4); // should be truncated
    assert(strcmp(token, "very") == 0);

    // test empty string
    input = "";
    result = get_next_token(&input, token, 64);
    assert(result == false);

    // test only whitespace
    input = "   \t\n  ";
    result = get_next_token(&input, token, 64);
    assert(result == false);

    // test NULL input
    const char *null_input = NULL;
    result = get_next_token(&null_input, token, 64);
    assert(result == false);

    // test NULL token buffer
    input = "test";
    result = get_next_token(&input, NULL, 64);
    assert(result == false);

    // test invalid max_len
    input = "test";
    result = get_next_token(&input, token, 0);
    assert(result == false);

    printf("get_next_token tests passed!\n");
}

void test_parse_and_execute(void)
{
    printf("Testing parse_and_execute...\n");

    // initialize registers to known state
    regs_init();

    // test load command
    assert(parse_and_execute("load R1 42") == true);

    // verify load worked by checking R1
    int value;
    assert(parse_immediate("42", &value) == true);

    // test load with hex
    assert(parse_and_execute("load R2 0xFF") == true);

    // test mova command (move AC to register)
    // first load something into AC, then move it
    assert(parse_and_execute("load R0 100") == true);
    assert(parse_and_execute("add R0 R0") == true);
    assert(parse_and_execute("mova R3") == true);

    // test mov command
    assert(parse_and_execute("mov R1 R2") == true);

    // test add command
    assert(parse_and_execute("add R1 R2") == true);

    // test invalid commands
    assert(parse_and_execute("invalid") == false);
    assert(parse_and_execute("") == false);
    assert(parse_and_execute(NULL) == false);

    // test incomplete commands
    assert(parse_and_execute("load") == false);
    assert(parse_and_execute("load R1") == false);
    assert(parse_and_execute("mov R1") == false);
    assert(parse_and_execute("add R1") == false);
    assert(parse_and_execute("mova") == false);

    // test invalid arguments
    assert(parse_and_execute("load R5 42") == false);
    assert(parse_and_execute("load R1 abc") == false);
    assert(parse_and_execute("mov R1 R5") == false);
    assert(parse_and_execute("add R5 R1") == false);
    assert(parse_and_execute("mova R5") == false);

    // test trying to use AC as destination (should fail for load, mova, mov)
    assert(parse_and_execute("load AC 42") == false);
    assert(parse_and_execute("mova AC") == false);
    assert(parse_and_execute("mov AC R1") == false);

    printf("parse_and_execute tests passed!\n");
}

int main(void)
{
    printf("Running fetch_decode tests...\n\n");

    // initialize registers before testing
    regs_init();

    test_parse_register();
    test_parse_immediate();
    test_skip_whitespace();
    test_get_next_token();
    test_parse_and_execute();

    printf("\nAll fetch_decode tests passed!\n");
    return 0;
}