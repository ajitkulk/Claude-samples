/**
 * Test cases for my_atoi()
 */

#include "atoi.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

/* ---------- simple test harness ---------- */

static int tests_run    = 0;
static int tests_passed = 0;

static void check(const char *description, int expected, int got) {
    tests_run++;
    if (expected == got) {
        tests_passed++;
        printf("[PASS] %s\n", description);
    } else {
        printf("[FAIL] %s  =>  expected %d, got %d\n", description, expected, got);
    }
}

/* ---------- test cases ---------- */

static void test_basic_positive(void) {
    check("\"123\"",            123,    my_atoi("123"));
    check("\"0\"",              0,      my_atoi("0"));
    check("\"1\"",              1,      my_atoi("1"));
    check("\"2147483647\"",     INT_MAX, my_atoi("2147483647"));
}

static void test_negative(void) {
    check("\"-123\"",           -123,   my_atoi("-123"));
    check("\"-1\"",             -1,     my_atoi("-1"));
    check("\"-2147483648\"",    INT_MIN, my_atoi("-2147483648"));
}

static void test_leading_whitespace(void) {
    check("\"  42\"",           42,     my_atoi("  42"));
    check("\"\\t-7\"",          -7,     my_atoi("\t-7"));
    check("\"\\n99\"",          99,     my_atoi("\n99"));
    check("\"   0\"",           0,      my_atoi("   0"));
}

static void test_explicit_plus_sign(void) {
    check("\"+5\"",             5,      my_atoi("+5"));
    check("\"+0\"",             0,      my_atoi("+0"));
    check("\"+2147483647\"",    INT_MAX, my_atoi("+2147483647"));
}

static void test_trailing_non_digits(void) {
    check("\"42abc\"",          42,     my_atoi("42abc"));
    check("\"  -7xyz\"",        -7,     my_atoi("  -7xyz"));
    check("\"123 456\"",        123,    my_atoi("123 456"));
}

static void test_no_valid_digits(void) {
    check("\"\"  (empty)",      0,      my_atoi(""));
    check("\"abc\"",            0,      my_atoi("abc"));
    check("\"   \"",            0,      my_atoi("   "));
    check("\"+\"",              0,      my_atoi("+"));
    check("\"-\"",              0,      my_atoi("-"));
}

static void test_null_input(void) {
    check("NULL pointer",       0,      my_atoi(NULL));
}

static void test_overflow(void) {
    /* Values beyond INT_MAX / INT_MIN should clamp */
    check("\"2147483648\" (INT_MAX+1)",   INT_MAX, my_atoi("2147483648"));
    check("\"9999999999\"",               INT_MAX, my_atoi("9999999999"));
    check("\"-2147483649\" (INT_MIN-1)",  INT_MIN, my_atoi("-2147483649"));
    check("\"-9999999999\"",              INT_MIN, my_atoi("-9999999999"));
}

static void test_leading_zeros(void) {
    check("\"007\"",            7,      my_atoi("007"));
    check("\"000123\"",         123,    my_atoi("000123"));
    check("\"-00042\"",         -42,    my_atoi("-00042"));
}

/* ---------- main ---------- */

int main(void) {
    printf("=== my_atoi test suite ===\n\n");

    test_basic_positive();
    test_negative();
    test_leading_whitespace();
    test_explicit_plus_sign();
    test_trailing_non_digits();
    test_no_valid_digits();
    test_null_input();
    test_overflow();
    test_leading_zeros();

    printf("\n=== Results: %d / %d passed ===\n", tests_passed, tests_run);
    return (tests_passed == tests_run) ? 0 : 1;
}
