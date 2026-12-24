/* Day 23 -- simulate MCU registers with volatile pointers
 *
 * Build:  .\tools\build.ps1 starters\d23_regs.c
 * Read week4.md Day 23 first.
 *
 * This is the exact shape of real driver code:
 *     *reg = (*reg & ~mask) | ((value << shift) & mask);
 * Learn the line above by heart. It is 80% of every GPIO/UART/TIMER driver.
 */

#include <stdio.h>
#include <stdint.h>
#include "selftest.h"

/* ------------------------------------------------------------------------ */
/* TODO                                                                      */
/* ------------------------------------------------------------------------ */

/* set the bits selected by mask */
void reg_set_bits(volatile uint32_t *reg, uint32_t mask)
{
    (void)reg; (void)mask;
}

/* clear the bits selected by mask */
void reg_clear_bits(volatile uint32_t *reg, uint32_t mask)
{
    (void)reg; (void)mask;
}

/* flip the bits selected by mask */
void reg_toggle_bits(volatile uint32_t *reg, uint32_t mask)
{
    (void)reg; (void)mask;
}

/* write value into the field defined by (mask, shift), keeping every other bit.
 * Example: mask = 0x0000000E (bits 1..3), shift = 1, value = 5
 *          -> bits 1..3 become 101 */
void reg_write_field(volatile uint32_t *reg, uint32_t mask, int shift, uint32_t value)
{
    (void)reg; (void)mask; (void)shift; (void)value;
}

/* read that same field back, shifted down to bit 0 */
uint32_t reg_read_field(uint32_t reg, uint32_t mask, int shift)
{
    (void)reg; (void)mask; (void)shift;
    return 0;
}

/* number of 1 bits (Brian Kernighan: x &= x - 1 clears the lowest set bit) */
int popcount32(uint32_t x)
{
    (void)x;
    return 0;
}

/* ------------------------------------------------------------------------ */
/* tests                                                                     */
/* ------------------------------------------------------------------------ */

int main(void)
{
    volatile uint32_t reg;

    TEST_BEGIN("Day 23: register bit surgery");

    /* --- set / clear / toggle --- */
    reg = 0x00000000u;
    reg_set_bits(&reg, 0x0000000Fu);
    CHECK_INT(reg, 0x0000000Fu);

    reg_clear_bits(&reg, 0x00000003u);
    CHECK_INT(reg, 0x0000000Cu);

    reg_toggle_bits(&reg, 0x0000000Fu);
    CHECK_INT(reg, 0x00000003u);

    /* --- write a field, other bits untouched --- */
    reg = 0xFFFF0000u;
    reg_write_field(&reg, 0x0000000Eu, 1, 5u);      /* bits 1..3 = 101 */
    CHECK_INT(reg, 0xFFFF000Au);                     /* high half preserved */
    CHECK_INT(reg_read_field(reg, 0x0000000Eu, 1), 5u);

    /* --- field value must be masked, not allowed to bleed --- */
    reg = 0u;
    reg_write_field(&reg, 0x0000000Eu, 1, 0xFFu);    /* 0xFF does not fit in 3 bits */
    CHECK_INT(reg, 0x0000000Eu);                     /* only 111 survives */

    /* --- read field of a plain value --- */
    CHECK_INT(reg_read_field(0x00001234u, 0x0000F000u, 12), 1u);

    /* --- popcount --- */
    CHECK_INT(popcount32(0x00000000u), 0);
    CHECK_INT(popcount32(0x00000001u), 1);
    CHECK_INT(popcount32(0x80000001u), 2);
    CHECK_INT(popcount32(0xFFFFFFFFu), 32);
    CHECK_INT(popcount32(0x0000000Fu), 4);

    return TEST_END();
}
