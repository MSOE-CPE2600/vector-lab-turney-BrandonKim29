/**************************************************************************
 * Filename: vector.h
 * Description: Declares the vector struct, constants, and all math/storage 
 * function prototypes.
 * Author: Brandon Kim
 * Date: 9/30/2025
 * Notes: gcc -Wall -Wextra -std=c11 main.c vector.c -o math
 **************************************************************************/
#ifndef VECTOR_H
#define VECTOR_H

#include <stdbool.h>

#define MAX_VECTORS 10
#define NAME_LEN    16

typedef struct {
    char   name[NAME_LEN];
    double x;
    double y;
    double z;
    bool   used;
} Vector;

Vector add_vectors   (Vector a, Vector b);
Vector sub_vectors   (Vector a, Vector b);
Vector scale_vector  (Vector a, double k);
double dot_product   (Vector a, Vector b);
Vector cross_product (Vector a, Vector b);

void   clear_store(void);
int    find_vector(const char *name);
int    save_vector(Vector v);
bool   get_vector(const char *name, Vector *out);
void   list_vectors(void);

void   print_vector(const char *label, Vector v);
void   print_scalar(const char *label, double s);

#endif

