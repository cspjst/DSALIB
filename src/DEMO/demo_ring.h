/**
 * Ring buffers: a plain one, then one filled by the timer interrupt. Written by Claude.
 */
#ifndef DEMO_RING_H
#define DEMO_RING_H

/**
 * offer, peek and poll on a ring of 4, including an offer refused when it is full
 * then a ring of 8 shared with INT 1Ch, which offers the next letter every tick (18.2 a second):
 * 10 letters printed as they arrive, then the program stalls until the ring fills and letters are lost,
 * then what was waiting is printed; takes about 1.5 seconds
 * Ctrl-C is ignored while INT 1Ch is hooked
 */
void demo_ring();

#endif
