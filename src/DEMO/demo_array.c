/**
 * Fixed capacity arrays of int, char and pointers. Written by Claude.
 */
#include <stdio.h>

#include "demo_array.h"
#include "../DSA/dsa_array.h"

static void squares() {
    static int buf[8];
    dsa_int_array_t a = {buf, 0, 8};
    int i = 1;
    while (dsa_array_append(a, i * i)) ++i;
    printf("squares, array of 8:");
    for (size_t n = 0; n < a.size; ++n) printf(" %d", a.values[n]);
    printf(", %d refused\n", i * i);
}

static void text() {
    static char buf[32];
    dsa_char_array_t line = {buf, 0, 32};
    for (char c = 'a'; c <= 'z'; ++c) {
        dsa_array_append(line, c);
        if (c == 'm') dsa_array_append(line, '-');
    }
    dsa_array_append(line, '\0');
    printf("text: %s\n", line.values);
}

static void pointers() {
    static char* names[] = { "CGALIB", "DOSLIB", "MOUSELIB", "DSALIB" };
    static void* buf[4];
    dsa_void_ptr_array_t list = {buf, 0, 4};
    for (size_t i = 0; i < 4; ++i) dsa_array_append(list, names[i]);
    printf("pointers, last to first:");
    while (list.size) printf(" %s", (char*)list.values[--list.size]);
    printf("\n");
}

void demo_array() {
    printf("\n--- dsa_array ---\n");
    squares();
    text();
    pointers();
}
