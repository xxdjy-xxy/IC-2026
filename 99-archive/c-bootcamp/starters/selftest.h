/* selftest.h -- a tiny zero-dependency test helper for the 30-day bootcamp.
 *
 * Why this exists:
 *   You should never finish an exercise by "it looks right". Every exercise in
 *   starters/ ships with real assertions, so the program tells you PASS or FAIL.
 *   This is the same idea as a unit test framework, just 30 lines.
 *
 * Usage:
 *     #include "selftest.h"
 *
 *     TEST_BEGIN("d01 basics");
 *     CHECK(1 + 1 == 2);
 *     CHECK_INT(my_max3(3, 9, 5), 9);
 *     TEST_END();               // prints the summary, returns 1 if any FAIL
 *
 * Build:
 *     .\tools\build.ps1 starters\d01_basics.c
 *
 * NOTE 1: ASCII only. Dev-C++ 5.11 and the Windows console will garble UTF-8.
 * NOTE 2: values are compared as `long`, and printed with %ld, on purpose.
 *         This MinGW build's printf does not understand %lld (GCC 4.9 on
 *         Windows still uses the old msvcrt formatter), so using %lld here
 *         would produce -Wformat warnings on every single TEST line.
 */
#ifndef SELFTEST_H
#define SELFTEST_H

#include <stdio.h>
#include <string.h>

static int st_pass = 0;
static int st_fail = 0;
static const char *st_name = "tests";

static void test_begin(const char *name)
{
    st_name = name;
    printf("\n==== %s ====\n", name);
}

/* CHECK(cond): cond is any boolean expression */
#define CHECK(cond)                                                        \
    do {                                                                   \
        if (cond) {                                                        \
            st_pass++;                                                     \
        } else {                                                           \
            st_fail++;                                                     \
            printf("  FAIL %s:%d   %s\n", __FILE__, __LINE__, #cond);      \
        }                                                                  \
    } while (0)

/* CHECK_INT(actual, expect): compares as long, prints both sides on failure */
#define CHECK_INT(actual, expect)                                          \
    do {                                                                   \
        long a_ = (long)(actual);                                          \
        long e_ = (long)(expect);                                          \
        if (a_ == e_) {                                                    \
            st_pass++;                                                     \
        } else {                                                           \
            st_fail++;                                                     \
            printf("  FAIL %s:%d   %s = %ld, expected %ld\n",              \
                   __FILE__, __LINE__, #actual, a_, e_);                   \
        }                                                                  \
    } while (0)

static int test_end(void)
{
    printf("---- %s: %d passed, %d failed ----\n", st_name, st_pass, st_fail);
    if (st_fail == 0) {
        printf("ALL GREEN\n\n");
        return 0;
    }
    printf("NOT DONE YET -- keep fixing\n\n");
    return 1;
}

/* Nicer names for the two bookends. */
#define TEST_BEGIN(name) test_begin(name)
#define TEST_END()       test_end()

#endif /* SELFTEST_H */
