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

int main(void)
{
    printf("Running fetch_decode tests...\n\n");

    // initialize registers before testing
    regs_init();

    test_parse_register();
    test_parse_immediate();

    printf("\nAll fetch_decode tests passed!\n");
    return 0;
}