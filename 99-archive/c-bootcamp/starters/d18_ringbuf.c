/* Day 18 -- ring buffer: the single most reused structure in embedded C
 *
 * Build:  .\tools\build.ps1 starters\d18_ringbuf.c
 * Read week3.md Day 18 first.
 *
 * Design choice used here: keep ONE slot empty, so
 *     empty : head == tail
 *     full  : (head + 1) % SIZE == tail
 * This costs 1 byte of capacity and makes the two states unambiguous.
 * The alternative is a separate count field -- also fine, but pick one and
 * be able to explain why.
 *
 * RB_SIZE must be a power of two so that "% RB_SIZE" can become "& (RB_SIZE-1)".
 */

#include <stdio.h>
#include <stdint.h>
#include "selftest.h"

#define RB_SIZE 16          /* power of two */

typedef struct {
    uint8_t  buf[RB_SIZE];
    volatile uint16_t head;     /* written by the producer only */
    volatile uint16_t tail;     /* written by the consumer only */
} RingBuf;

/* ------------------------------------------------------------------------ */
/* TODO                                                                      */
/* ------------------------------------------------------------------------ */

void rb_init(RingBuf *rb)
{
    (void)rb;
}

/* push one byte. return 1 on success, 0 if the buffer is full. */
int rb_put(RingBuf *rb, uint8_t byte)
{
    (void)rb; (void)byte;
    return 0;
}

/* pop one byte into *out. return 1 on success, 0 if empty. */
int rb_get(RingBuf *rb, uint8_t *out)
{
    (void)rb; (void)out;
    return 0;
}

/* number of bytes currently stored */
uint16_t rb_count(const RingBuf *rb)
{
    (void)rb;
    return 0;
}

int rb_is_empty(const RingBuf *rb)
{
    (void)rb;
    return 1;
}

int rb_is_full(const RingBuf *rb)
{
    (void)rb;
    return 0;
}

/* push up to n bytes, return how many were actually written.
 * Must handle the wrap-around: part of the data goes at the end of buf[],
 * the rest at the beginning. */
uint16_t rb_put_block(RingBuf *rb, const uint8_t *src, uint16_t n)
{
    (void)rb; (void)src; (void)n;
    return 0;
}

/* pop up to n bytes, return how many were actually read. Same wrap problem. */
uint16_t rb_get_block(RingBuf *rb, uint8_t *dst, uint16_t n)
{
    (void)rb; (void)dst; (void)n;
    return 0;
}

/* ------------------------------------------------------------------------ */
/* tests                                                                     */
/* ------------------------------------------------------------------------ */

int main(void)
{
    RingBuf rb;
    uint8_t v;
    uint8_t src[10];
    uint8_t dst[10];
    int i, ok;
    static const uint16_t CAP = RB_SIZE - 1;   /* one slot is sacrificed */

    TEST_BEGIN("Day 18: ring buffer");

    /* --- empty state --- */
    rb_init(&rb);
    CHECK_INT(rb_is_empty(&rb), 1);
    CHECK_INT(rb_is_full(&rb), 0);
    CHECK_INT(rb_count(&rb), 0);
    CHECK_INT(rb_get(&rb, &v), 0);          /* pop from empty must fail, not crash */

    /* --- one in, one out --- */
    CHECK_INT(rb_put(&rb, 0x11), 1);
    CHECK_INT(rb_count(&rb), 1);
    CHECK_INT(rb_get(&rb, &v), 1);
    CHECK_INT(v, 0x11);
    CHECK_INT(rb_is_empty(&rb), 1);

    /* --- fill to capacity, then one more must fail --- */
    for (i = 0; i < (int)CAP; i++) {
        CHECK_INT(rb_put(&rb, (uint8_t)i), 1);
    }
    CHECK_INT(rb_is_full(&rb), 1);
    CHECK_INT(rb_count(&rb), CAP);
    CHECK_INT(rb_put(&rb, 0xEE), 0);        /* full: reject, do not overwrite */

    /* --- drain: order must be preserved --- */
    ok = 1;
    for (i = 0; i < (int)CAP; i++) {
        if (!rb_get(&rb, &v)) { ok = 0; break; }
        if (v != (uint8_t)i)  { ok = 0; break; }
    }
    CHECK_INT(ok, 1);
    CHECK_INT(rb_is_empty(&rb), 1);
    CHECK_INT(rb_get(&rb, &v), 0);

    /* --- wrap-around stress: 100 rounds of put/get --- */
    ok = 1;
    for (i = 0; i < 100; i++) {
        if (!rb_put(&rb, (uint8_t)i)) { ok = 0; break; }
        if (!rb_get(&rb, &v))         { ok = 0; break; }
        if (v != (uint8_t)i)          { ok = 0; break; }
    }
    CHECK_INT(ok, 1);
    CHECK_INT(rb_count(&rb), 0);

    /* --- block write across the wrap point --- */
    rb_init(&rb);
    for (i = 0; i < 10; i++) { src[i] = (uint8_t)(0xA0 + i); }
    CHECK_INT(rb_put_block(&rb, src, 10), 10);
    CHECK_INT(rb_count(&rb), 10);
    CHECK_INT(rb_get_block(&rb, dst, 10), 10);
    CHECK_INT(memcmp(src, dst, 10), 0);

    /* --- block write when it does not fit --- */
    rb_init(&rb);
    CHECK_INT(rb_put_block(&rb, src, 10), 10);
    CHECK_INT(rb_put_block(&rb, src, 10), (int)(CAP - 10));   /* partial */
    CHECK_INT(rb_is_full(&rb), 1);

    return TEST_END();
}
