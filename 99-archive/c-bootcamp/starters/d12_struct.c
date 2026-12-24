/* Day 12 -- struct layout, padding, union, bit-fields
 *
 * Build:  .\tools\build.ps1 starters\d12_struct.c
 * Read week2.md Day 12 first.
 *
 * The most valuable part of this file is NOT the TODO functions, it is the
 * sizeof() tests. Predict every number on paper BEFORE you run it.
 */

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include "selftest.h"

/* ------------------------------------------------------------------------ */
/* two structs with the same members, different order                     */
/* ------------------------------------------------------------------------ */

struct A { char a; int b; short c; };   /* predict: ? bytes */
struct B { int b; short c; char a; };   /* predict: ? bytes */

/* ------------------------------------------------------------------------ */
/* TODO                                                                      */
/* ------------------------------------------------------------------------ */

/* reinterpret a float's bits as uint32_t.
 * 1.0f -> 0x3F800000, -1.0f -> 0xBF800000, 0.5f -> 0x3F000000
 * HINT: union { float f; uint32_t u; } -- type punning through a union is
 * well defined in C (it is NOT well defined in C++). */
uint32_t float_to_bits(float f)
{
    (void)f;
    return 0;
}

/* 1 if this machine is little endian, else 0 */
int is_little_endian(void)
{
    return 0;
}

/* a fake control register, the way textbooks draw it */
struct CtrlReg {
    unsigned enable : 1;    /* bit 0     */
    unsigned mode   : 3;    /* bit 1..3  */
    unsigned irq    : 1;    /* bit 4     */
    unsigned rsv    : 11;   /* bit 5..15 */
};

/* set the mode field, leave enable/irq alone */
void ctrl_set_mode(struct CtrlReg *r, unsigned mode)
{
    (void)r; (void)mode;
}

/* ------------------------------------------------------------------------ */
/* tests                                                                     */
/* ------------------------------------------------------------------------ */

int main(void)
{
    struct CtrlReg r;

    TEST_BEGIN("Day 12: layout, union, bit-fields");

    /* --- padding: the number you must be able to explain --- */
    CHECK_INT(sizeof(struct A), 12);    /* char, pad3, int, short, pad2 */
    CHECK_INT(sizeof(struct B), 8);     /* int, short, char, pad1      */
    CHECK_INT(offsetof(struct A, a), 0);
    CHECK_INT(offsetof(struct A, b), 4);
    CHECK_INT(offsetof(struct A, c), 8);

    /* A tip: reordering members saved 4 bytes per object. On an MCU with
     * 20 KB of RAM, 1000 of these = 4 KB = 20% of your memory. */

    /* --- union: see the bits of a float --- */
    CHECK_INT(float_to_bits(1.0f),  0x3F800000u);
    CHECK_INT(float_to_bits(-1.0f), 0xBF800000u);
    CHECK_INT(float_to_bits(0.5f),  0x3F000000u);

    /* --- endianness --- */
    CHECK_INT(is_little_endian(), 1);   /* x86 / 51 / STM32 are all little endian */

    /* --- bit-fields --- */
    CHECK_INT(sizeof(struct CtrlReg), 4);
    r.enable = 0; r.mode = 0; r.irq = 0; r.rsv = 0;
    ctrl_set_mode(&r, 5);
    CHECK_INT(r.mode, 5);
    CHECK_INT(r.enable, 0);
    CHECK_INT(r.irq, 0);

    r.enable = 1;
    r.irq = 1;
    ctrl_set_mode(&r, 2);
    CHECK_INT(r.enable, 1);
    CHECK_INT(r.mode, 2);
    CHECK_INT(r.irq, 1);

    return TEST_END();
}
