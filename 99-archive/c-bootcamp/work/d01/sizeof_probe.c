#include <stdio.h>

int main(void)
{
    /* Predictions made before running. Keep the wrong ones for comparison. */
    /*
    char        = 2
    short       = 4
    int         = 4
    long        = 8
    long long   = 8
    float       = 4
    double      = 8
    int *       = 4
    char *      = 4
    char[10]    = 20
    */

    /*
    Q1: Wrong predictions: char, short, long, int*, char*, char[10].
    Q2: All pointers are 8 bytes here because this is a 64-bit build.
    Q3: char[10] is an array type, so sizeof sees 10 bytes, not a pointer.
    Q4: On 51, int is usually 16 bits; pointers are 1-3 bytes.
    */

    printf("%-12s %8s %8s\n", "type", "predict", "actual");
    printf("-----------------------------\n");

    printf("%-12s %8u %8u\n", "char",      2u, (unsigned)sizeof(char));
    printf("%-12s %8u %8u\n", "short",     4u, (unsigned)sizeof(short));
    printf("%-12s %8u %8u\n", "int",       4u, (unsigned)sizeof(int));
    printf("%-12s %8u %8u\n", "long",      8u, (unsigned)sizeof(long));
    printf("%-12s %8u %8u\n", "long long", 8u, (unsigned)sizeof(long long));
    printf("%-12s %8u %8u\n", "float",     4u, (unsigned)sizeof(float));
    printf("%-12s %8u %8u\n", "double",    8u, (unsigned)sizeof(double));
    printf("%-12s %8u %8u\n", "int *",     4u, (unsigned)sizeof(int *));
    printf("%-12s %8u %8u\n", "char *",    4u, (unsigned)sizeof(char *));
    printf("%-12s %8u %8u\n", "char[10]", 20u, (unsigned)sizeof(char[10]));

    return 0;
}
