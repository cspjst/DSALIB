/**
 * Ring buffers: a plain one, then one filled by the timer interrupt. Written by Claude.
 */
#include <dos.h>
#include <signal.h>
#include <stdio.h>

#include "demo_ring.h"
#include "../DSA/dsa_ring.h"

#define DEMO_TICK_INT   0x1C    // BIOS user timer tick, 18.2 a second
#define DEMO_LIVE       10      // letters to print as they arrive
#define DEMO_LOST       3       // stall until this many are refused

static char tick_buf[8];
static dsa_isr_char_ring_t ticks = dsa_ring_make(tick_buf);
static volatile unsigned lost;
static char letter;
static void (__interrupt __far* old_tick)();

// the producer: only ever offers
static void __interrupt __far on_tick() {
    if (!dsa_ring_offer(ticks, letter)) ++lost;
    letter = (letter == 'Z') ? 'A' : letter + 1;
    _chain_intr(old_tick);
}

static void plain() {
    static char buf[4];
    dsa_char_ring_t ring = dsa_ring_make(buf);
    char c;
    printf("ring of 4:\n");
    for (const char* p = "HELLO"; *p; ++p)
        printf("  offer %c: %s\n", *p, dsa_ring_offer(ring, *p) ? "ok" : "full");
    if (dsa_ring_peek(ring, &c)) printf("  peek: %c, still %u in the ring\n", c, (unsigned)(ring.tail - ring.head));
    printf("  poll:");
    while (dsa_ring_poll(ring, &c)) printf(" %c", c);
    printf(", empty\n");
}

// the consumer: only ever polls
static void timer() {
    void (*old_sigint)(int);
    unsigned n = 0;
    char c;

    ticks.head = ticks.tail = 0;
    lost = 0;
    letter = 'A';
    printf("ring of 8, filled by the timer interrupt:\n  as they arrive:");
    fflush(stdout);

    old_sigint = signal(SIGINT, SIG_IGN);       // leaving by Ctrl-C would leave INT 1Ch hooked
    old_tick = _dos_getvect(DEMO_TICK_INT);
    _dos_setvect(DEMO_TICK_INT, on_tick);
    while (n < DEMO_LIVE) {
        if (dsa_ring_poll(ticks, &c)) {
            printf(" %c", c);
            fflush(stdout);
            ++n;
        }
    }
    while (lost < DEMO_LOST);                   // busy elsewhere, not polling
    _dos_setvect(DEMO_TICK_INT, old_tick);
    signal(SIGINT, old_sigint);

    printf("\n  waiting after a stall:");
    while (dsa_ring_poll(ticks, &c)) printf(" %c", c);
    printf(", %u lost\n", lost);
}

void demo_ring() {
    printf("\n--- dsa_ring ---\n");
    plain();
    timer();
}
