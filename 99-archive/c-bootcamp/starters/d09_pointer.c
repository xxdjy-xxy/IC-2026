/* Day 9 -- pointers, strings, "returning multiple values through pointers"
 *
 * Build:  .\tools\build.ps1 starters\d09_pointer.c
 * Read week2.md Day 8 and Day 9 first. Draw the memory picture on paper.
 *
 * Rule for this file: implement my_* by hand. Do not call strlen/strcpy/strcmp
 * inside them (you may call them in the tests to cross-check).
 */

#include <stdio.h>
#include <stddef.h>
#include "selftest.h"

/* ------------------------------------------------------------------------ */
/* TODO                                                                      */
/* ------------------------------------------------------------------------ */

/* length of s, not counting the terminating '\0' */
size_t my_strlen(const char *s)
{
    (void)s;
    return 0;
}

/* copy src (including '\0') into dst, return dst.
 * Classic pointer version, no [] indexing. */
char *my_strcpy(char *dst, const char *src)
{
    (void)dst; (void)src;
    return dst;
}

/* negative if a < b, 0 if equal, positive if a > b.
 * Return the difference of the first differing characters. */
int my_strcmp(const char *a, const char *b)
{
    (void)a; (void)b;
    return 0;
}

/* parse leading integer. Handles leading spaces and one '+' or '-'.
 * Stops at the first non-digit. "   -123abc" -> -123, "abc" -> 0, "" -> 0 */
int my_atoi(const char *s)
{
    (void)s;
    return 0;
}

/* swap the two ints pointed at */
void swap_int(int *a, int *b)
{
    (void)a; (void)b;
}

/* return a pointer to the largest element (n >= 1).
 * This is how you "return a position" instead of an index. */
int *find_max_ptr(int *a, int n)
{
    (void)a; (void)n;
    return a;
}

/* one function, three results, through pointers.
 * This is the shape of nearly every HAL_* function you will meet in STM32. */
void array_stats(const int *a, int n, int *out_min, int *out_max, int *out_sum)
{
    (void)a; (void)n; (void)out_min; (void)out_max; (void)out_sum;
}

/* ------------------------------------------------------------------------ */
/* tests                                                                     */
/* ------------------------------------------------------------------------ */

int main(void)
{
    char buf[32];
    char buf2[32];
    int a[6] = { 4, 8, 1, 9, 3, 7 };
    int x = 1, y = 2;
    int mn = 0, mx = 0, sum = 0;

    TEST_BEGIN("Day 9: pointers and strings");

    /* --- strlen --- */
    CHECK_INT(my_strlen(""),    0);
    CHECK_INT(my_strlen("a"),   1);
    CHECK_INT(my_strlen("abc"), 3);
    CHECK_INT(my_strlen("abc"), (int)strlen("abc"));   /* cross check with libc */

    /* --- strcpy --- */
    CHECK(my_strcpy(buf, "hello") == buf);             /* must return dst */
    CHECK_INT(strcmp(buf, "hello"), 0);
    my_strcpy(buf, "");
    CHECK_INT(buf[0], 0);                              /* '\0' must be copied */

    /* --- strcmp --- */
    CHECK_INT(my_strcmp("abc", "abc"), 0);
    CHECK(my_strcmp("abc", "abd") < 0);
    CHECK(my_strcmp("abd", "abc") > 0);
    CHECK(my_strcmp("abc", "abcd") < 0);               /* prefix is smaller */
    CHECK_INT(my_strcmp("", ""), 0);

    /* --- atoi --- */
    CHECK_INT(my_atoi("0"),          0);
    CHECK_INT(my_atoi("-123"),    -123);
    CHECK_INT(my_atoi("+42"),       42);
    CHECK_INT(my_atoi("   -123abc"), -123);
    CHECK_INT(my_atoi("abc"),        0);
    CHECK_INT(my_atoi(""),           0);

    /* --- swap --- */
    swap_int(&x, &y);
    CHECK_INT(x, 2);
    CHECK_INT(y, 1);

    /* --- pointer arithmetic --- */
    CHECK_INT(find_max_ptr(a, 6) - a, 3);              /* a[3] == 9 */

    /* --- multiple outputs through pointers --- */
    array_stats(a, 6, &mn, &mx, &sum);
    CHECK_INT(mn,  1);
    CHECK_INT(mx,  9);
    CHECK_INT(sum, 32);

    (void)buf2;                                        /* keep the compiler quiet */

    return TEST_END();
}
