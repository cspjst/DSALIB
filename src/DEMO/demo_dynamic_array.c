/**
 * Growable arrays of int, char and pointers. Written by Claude.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "demo_dynamic_array.h"
#include "../DSA/dsa_dynamic_array.h"

#define DEMO_SQUARES    1000

static void squares() {
    dsa_dynamic_int_array_t a = {0};
    size_t capacity = 0;
    long sum = 0;
    printf("%u squares:\n", DEMO_SQUARES);
    for (unsigned i = 0; i < DEMO_SQUARES; ++i) {
        dsa_dynamic_array_push_back(a, (int)((i % 100) * (i % 100)));      // % 100 keeps the square in an int
        if (a.capacity != capacity) {
            capacity = a.capacity;
            printf("  append %4u: capacity now %u\n", i + 1, (unsigned)capacity);
        }
    }
    dsa_dynamic_array_for_each(int, n, a) sum += *n;
    printf("  size %u, a[12] = %d, a[99] = %d, sum %ld\n", (unsigned)a.size, dsa_dynamic_array_get(a, 12), dsa_dynamic_array_get(a, 99), sum);
    dsa_dynamic_array_clear(a);
    printf("  clear: size %u, capacity still %u\n", (unsigned)a.size, (unsigned)a.capacity);
    dsa_dynamic_array_free(a);
}

static void text() {
    dsa_dynamic_char_array_t line = {0};
    for (char c = 'a'; c <= 'z'; ++c) {
        dsa_dynamic_array_push_back(line, c);
        if (c == 'm') dsa_dynamic_array_push_back(line, '-');
    }
    dsa_dynamic_array_push_back(line, '\0');
    printf("text: %s\n", line.values);
    dsa_dynamic_array_free(line);
}

// frees one string, and says so
static void free_name(char* name) {
    printf(" %s", name);
    free(name);
}

// each element is a string of its own on the heap, so the pointees are freed first, then the array
static void pointers() {
    static char* names[] = { "CGALIB", "DOSLIB", "MOUSELIB", "DSALIB" };
    dsa_dynamic_void_ptr_array_t list = {0};
    for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); ++i) {
        char* name = malloc(strlen(names[i]) + 1);
        if (!name) break;
        strcpy(name, names[i]);
        dsa_dynamic_array_push_back(list, name);
    }
    printf("pointers:");
    dsa_dynamic_array_for_each(void*, p, list) printf(" %s", (char*)*p);
    printf("\n  freed:");
    dsa_dynamic_array_for_each(void*, p, list) free_name(*p);
    dsa_dynamic_array_free(list);
    printf(", size now %u\n", (unsigned)list.size);
}

void demo_dynamic_array() {
    printf("\n--- dsa_dynamic_array ---\n");
    squares();
    text();
    pointers();
}
