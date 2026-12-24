/* Day 5 -- arrays, sorting, binary search
 *
 * Build:  .\tools\build.ps1 starters\d05_array.c
 * Read week1.md Day 5 first. Fill in the TODOs, keep the tests as they are.
 */

#include <stdio.h>
#include "selftest.h"

/* ------------------------------------------------------------------------ */
/* TODO                                                                      */
/* ------------------------------------------------------------------------ */

/* classic bubble sort, ascending */
void bubble_sort(int *a, int n)
{
    (void)a; (void)n;
}

/* insertion sort, ascending. Tip: shift elements, do not swap in the inner loop. */
void insertion_sort(int *a, int n)
{
    (void)a; (void)n;
}

/* binary search on a sorted array. return index, or -1 if not found.
 * Edge cases you must survive: n == 0, n == 1, key smaller than a[0],
 * key bigger than a[n-1].
 * Do NOT write (lo + hi) / 2 -- it can overflow. Use lo + (hi - lo) / 2. */
int my_bsearch(const int *a, int n, int key)
{
    (void)a; (void)n; (void)key;
    return -1;
}

/* largest element. n is guaranteed >= 1. */
int array_max(const int *a, int n)
{
    (void)a; (void)n;
    return 0;
}

/* reverse in place, both ends toward the middle */
void reverse_array(int *a, int n)
{
    (void)a; (void)n;
}

/* mean * 10, rounded to nearest integer. {60,70,80} -> 700
 * Keep it integer: sum * 10 / n, then round. */
int avg_x10(const int *a, int n)
{
    (void)a; (void)n;
    return 0;
}

/* in-place transpose of a 3x3 matrix: m[i][j] <-> m[j][i] */
void matrix_transpose3(int m[3][3])
{
    (void)m;
}

/* ------------------------------------------------------------------------ */
/* tests                                                                     */
/* ------------------------------------------------------------------------ */

int main(void)
{
    int a[8] = { 5, 2, 9, 1, 7, 3, 8, 6 };
    int s[6] = { 1, 3, 5, 7, 9, 11 };
    int r[5] = { 1, 2, 3, 4, 5 };
    int g[3] = { 60, 70, 80 };
    int m[3][3] = { {1, 2, 3}, {4, 5, 6}, {7, 8, 9} };
    int i;

    TEST_BEGIN("Day 5: arrays, sort, binary search");

    /* --- bubble sort --- */
    bubble_sort(a, 8);
    CHECK_INT(a[0], 1);
    CHECK_INT(a[7], 9);
    for (i = 1; i < 8; i++) {
        if (a[i - 1] > a[i]) { break; }
    }
    CHECK_INT(i, 8);                      /* loop must run to the end = sorted */

    /* --- insertion sort, fresh data --- */
    a[0] = 5; a[1] = 2; a[2] = 9; a[3] = 1;
    a[4] = 7; a[5] = 3; a[6] = 8; a[7] = 6;
    insertion_sort(a, 8);
    for (i = 1; i < 8; i++) {
        if (a[i - 1] > a[i]) { break; }
    }
    CHECK_INT(i, 8);
    CHECK_INT(a[0], 1);

    /* --- binary search: normal + every edge --- */
    CHECK_INT(my_bsearch(s, 6, 7),  3);
    CHECK_INT(my_bsearch(s, 6, 1),  0);
    CHECK_INT(my_bsearch(s, 6, 11), 5);
    CHECK_INT(my_bsearch(s, 6, 4), -1);
    CHECK_INT(my_bsearch(s, 6, 0), -1);
    CHECK_INT(my_bsearch(s, 6, 12), -1);
    CHECK_INT(my_bsearch(s, 0, 7), -1);   /* empty */
    CHECK_INT(my_bsearch(s, 1, 1), 0);    /* one element, found */
    CHECK_INT(my_bsearch(s, 1, 3), -1);   /* one element, missing */

    /* --- max / reverse / average --- */
    CHECK_INT(array_max(a, 8), 9);
    reverse_array(r, 5);
    CHECK_INT(r[0], 5);
    CHECK_INT(r[4], 1);
    CHECK_INT(avg_x10(g, 3), 700);

    /* --- matrix transpose --- */
    matrix_transpose3(m);
    CHECK_INT(m[0][1], 4);
    CHECK_INT(m[1][0], 2);
    CHECK_INT(m[0][2], 7);
    CHECK_INT(m[2][0], 3);

    return TEST_END();
}
