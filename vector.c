/**************************************************************************
 * Filename: vector.c
 * Description: Implements the vector math, storage management, and 
 * printing functions.
 *
 * Author: Brandon Kim
 * Date: 9/30/2025
 * Notes: gcc -Wall -Wextra -std=c11 main.c vector.c -o math
 **************************************************************************/
#include "vector.h"
#include <stdio.h>
#include <string.h>

static Vector store[MAX_VECTORS];

Vector add_vectors(Vector a, Vector b) {
    Vector r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    r.used = true;
    return r;
}

Vector sub_vectors(Vector a, Vector b) {
    Vector r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    r.used = true;
    return r;
}

Vector scale_vector(Vector a, double k) {
    Vector r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    r.used = true;
    return r;
}

double dot_product(Vector a, Vector b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

Vector cross_product(Vector a, Vector b) {
    Vector r;
    r.x = a.y*b.z - a.z*b.y;
    r.y = a.z*b.x - a.x*b.z;
    r.z = a.x*b.y - a.y*b.x;
    r.used = true;
    return r;
}

void clear_store(void) {
    for (int i = 0; i < MAX_VECTORS; i++) {
        store[i].used = false;
    }
}

int find_vector(const char *name) {
    for (int i = 0; i < MAX_VECTORS; i++) {
        if (store[i].used && strcmp(store[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int save_vector(Vector v) {
    int idx = find_vector(v.name);
    if (idx >= 0) {
        store[idx] = v;
        store[idx].used = true;
        return 0;
    }
    for (int i = 0; i < MAX_VECTORS; i++) {
        if (!store[i].used) {
            store[i] = v;
            store[i].used = true;
            return 0;
        }
    }
    return -1;
}

bool get_vector(const char *name, Vector *out) {
    int idx = find_vector(name);
    if (idx < 0) {
        return false;
    }
    *out = store[idx];
    return true;
}

void list_vectors(void) {
    int any = 0;
    for (int i = 0; i < MAX_VECTORS; i++) {
        if (store[i].used) {
            print_vector(store[i].name, store[i]);
            any = 1;
        }
    }
    if (!any) {
        puts("(empty)");
    }
}

void print_vector(const char *label, Vector v) {
    printf("%s: (%.2f, %.2f, %.2f)\n", label, v.x, v.y, v.z);
}

void print_scalar(const char *label, double s) {
    printf("%s = %.2f\n", label, s);
}
