/**
 * Fixed capacity arrays of int, char and pointers. Written by Claude.
 */
#include <stdio.h>

#include "demo_array.h"
#include "../DSA/dsa_array.h"

static void squares() {
    static int buf[8];
    dsa_int_array_t a = dsa_array_make(buf);
    int i = 1;
    while (dsa_array_push_back(a, i * i)) ++i;
    printf("squares, array of 8:");
    dsa_array_for_each(int, n, a) printf(" %d", *n);
    printf(", %d refused\n", i * i);
}

static void show(const char* what, dsa_int_array_t* a) {
    printf("  %-14s", what);
    dsa_array_for_each(int, n, *a) printf(" %d", *n);
    printf("\n");
}

static void changes() {
    static int buf[8];
    dsa_int_array_t a = dsa_array_make(buf);
    int last, x;
    for (int k = 1; k <= 5; ++k) dsa_array_push_back(a, k * 10);
    printf("changes:\n");
    show("start", &a);
    a.at[0] += 1;
    show("at[0] += 1", &a);
    x = 30;
    printf("  find 30        index %u\n", (unsigned)dsa_array_find(a, x));
    x = 99;
    printf("  find 99        index %u, size %u: not found\n", (unsigned)dsa_array_find(a, x), (unsigned)a.size);
    x = 40;
    dsa_array_erase(a, dsa_array_find(a, x));   // chained: erase the first 40
    show("erase find 40", &a);
    dsa_array_erase(a, 1);                      // the rest move down: order kept
    show("erase 1", &a);
    x = 11;
    dsa_array_erase_unordered(a, dsa_array_find(a, x));     // chained: the last element fills the gap
    show("unordered 11", &a);
    if (dsa_array_back(a, &last)) printf("  back           %d\n", last);
    printf("  pop_back      ");
    while (dsa_array_pop_back(a, &last)) printf(" %d", last);
    printf(", empty\n");
}

static void text() {
    static char buf[32];
    dsa_char_array_t line = dsa_array_make(buf);
    for (char c = 'a'; c <= 'z'; ++c) {
        dsa_array_push_back(line, c);
        if (c == 'm') dsa_array_push_back(line, '-');
    }
    dsa_array_push_back(line, '\0');
    printf("text: %s\n", line.at);
}

static void pointers() {
    static char* names[] = { "CGALIB", "DOSLIB", "MOUSELIB", "DSALIB" };
    static void* buf[4];
    dsa_void_ptr_array_t list = dsa_array_make(buf);
    for (size_t i = 0; i < 4; ++i) dsa_array_push_back(list, names[i]);
    printf("pointers:");
    dsa_array_for_each(void*, p, list) printf(" %s", (char*)*p);
    printf("\n");
}

void demo_array() {
    printf("\n--- dsa_array ---\n");
    squares();
    changes();
    text();
    pointers();
}
