/* Day 1 -- types, printf/scanf, sizeof, integer division
 *
 * Build:  .\tools\build.ps1 starters\d01_basics.c
 *
 * Instructions:
 *   1. Read week1.md Day 1 first.
 *   2. Fill in every function marked TODO. Do not change the tests.
 *   3. Run. The program grades itself: "ALL GREEN" means you are done.
 *   4. When green, re-write the whole file from scratch once more, from an
 *      empty file. That second pass is what actually sticks.
 */

#include <stdio.h>
#include "selftest.h"

/* ------------------------------------------------------------------------ */
/* TODO: implement these. Currently they all return 0 and the tests fail.    */
/* ------------------------------------------------------------------------ */

/* largest of three */
int my_max3(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    return 0;
}

/* return 1 if year is a leap year, else 0.
 * rule: divisible by 4 AND (not divisible by 100 OR divisible by 400) */
int is_leap(int year)
{
    (void)year;
    return 0;
}

/* Fahrenheit -> Celsius, returned as celsius * 10 rounded to nearest int.
 * 212.0F -> 1000,  32.0F -> 0,  -40.0F -> -400
 * HINT: this is the integer-division trap exercise. 5/9 is 0, 5.0/9.0 is not. */
int f2c_times10(double f)
{
    (void)f;
    return 0;
}

/* number of decimal digits, sign ignored.
 * 0 -> 1,  7 -> 1,  12345 -> 5,  -42 -> 2 */
int digits_of(int n)
{
    (void)n;
    return 0;
}

/* sum of decimal digits, sign ignored. 12345 -> 15, -42 -> 6, 0 -> 0 */
int sum_digits(int n)
{
    (void)n;
    return 0;
}

/* bit 0 becomes bit 7, bit 1 becomes bit 6, ... (8-bit reverse)
 * 0x01 -> 0x80,  0xB4 -> 0x2D,  0xFF -> 0xFF */
unsigned char reverse_bits8(unsigned char v)
{
    (void)v;
    return 0;
}

/* ------------------------------------------------------------------------ */
/* tests -- do not modify                                                   */
/* ------------------------------------------------------------------------ */

int main(void)
{
    int a3[3] = { 1, 2, 3 };

    TEST_BEGIN("Day 1: types, division, bits");

    /* sizeof: write your prediction in the margins, then let the test tell you */
    CHECK_INT(sizeof(char),      1);
    CHECK_INT(sizeof(short),     2);
    CHECK_INT(sizeof(int),       4);
    CHECK_INT(sizeof(int *),  sizeof(void *));   /* pointers all same size */
    CHECK_INT(sizeof(a3),     sizeof(int) * 3);  /* array keeps its size here */

    CHECK_INT(my_max3(3, 9, 5), 9);
    CHECK_INT(my_max3(9, 9, 9), 9);
    CHECK_INT(my_max3(-1, -5, -3), -1);

    CHECK_INT(is_leap(2024), 1);
    CHECK_INT(is_leap(2000), 1);
    CHECK_INT(is_leap(1900), 0);
    CHECK_INT(is_leap(2023), 0);

    CHECK_INT(f2c_times10(212.0), 1000);
    CHECK_INT(f2c_times10(32.0),  0);
    CHECK_INT(f2c_times10(-40.0), -400);

    CHECK_INT(digits_of(0),     1);
    CHECK_INT(digits_of(7),     1);
    CHECK_INT(digits_of(12345), 5);
    CHECK_INT(digits_of(-42),   2);

    CHECK_INT(sum_digits(12345), 15);
    CHECK_INT(sum_digits(-42),   6);
    CHECK_INT(sum_digits(0),     0);

    CHECK_INT(reverse_bits8(0x01), 0x80);
    CHECK_INT(reverse_bits8(0xB4), 0x2D);
    CHECK_INT(reverse_bits8(0xFF), 0xFF);
    CHECK_INT(reverse_bits8(0x00), 0x00);

    return TEST_END();
}
