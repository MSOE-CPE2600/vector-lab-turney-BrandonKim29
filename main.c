/**************************************************************************
 * Filename: main.c
 * Description: Starts the program and hands control to the 
 * interactive prompt
 * functions.
 * Author: Brandon Kim
 * Date: 9/30/2025
 * Notes: compile with gcc -Wall -Wextra -std=c11 main.c vector.c -o math
 **************************************************************************/
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "vector.h"

static void trim_right(char *s) {
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) {
        s[--n] = '\0';
    }
}

static void replace_commas(char *s) {
    while (*s) {
        if (*s == ',') {
            *s = ' ';
        }
        s++;
    }
}

static int is_number(const char *s) {
    if (s == NULL || *s == '\0') {
        return 0;
    }
    char *end = NULL;
    (void)strtod(s, &end);
    return end != s && *end == '\0';
}

static int parse_xyz(const char *s, double *x, double *y, double *z) {
    char buf[128];
    strncpy(buf, s, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    replace_commas(buf);
    int n = sscanf(buf, "%lf %lf %lf", x, y, z);
    if (n == 3) {
        return 1;
    }
    if (n == 2) {
        *z = 0.0;
        return 1;
    }
    return 0;
}

static int both_vectors(const char *a, const char *b, Vector *va, Vector *vb) {
    return !is_number(a) && !is_number(b) && get_vector(a, va) && get_vector(b, vb);
}


static int eval_expression(const char *rhs, Vector *vout, double *sout) {
    double x, y, z;

    if (parse_xyz(rhs, &x, &y, &z)) {
        vout->x = x;
        vout->y = y;
        vout->z = z;
        vout->used = true;
        strncpy(vout->name, "ans", NAME_LEN - 1);
        vout->name[NAME_LEN - 1] = '\0';
        return 1;
    }

    char left[NAME_LEN];
    char right[NAME_LEN];
    char op;

    if (sscanf(rhs, " %15s %c %15s ", left, &op, right) != 3) {
        return 0;
    }

    Vector va, vb;

    switch (op) {
        case '+': {
            if (both_vectors(left, right, &va, &vb)) {
                *vout = add_vectors(va, vb);
                strncpy(vout->name, "ans", NAME_LEN - 1);
                vout->name[NAME_LEN - 1] = '\0';
                vout->used = true;
                return 1;
            }
            return 0;
        }

        case '-': {
            if (both_vectors(left, right, &va, &vb)) {
                *vout = sub_vectors(va, vb);
                strncpy(vout->name, "ans", NAME_LEN - 1);
                vout->name[NAME_LEN - 1] = '\0';
                vout->used = true;
                return 1;
            }
            return 0;
        }

        case 'x': {
            if (both_vectors(left, right, &va, &vb)) {
                *vout = cross_product(va, vb);
                strncpy(vout->name, "ans", NAME_LEN - 1);
                vout->name[NAME_LEN - 1] = '\0';
                vout->used = true;
                return 1;
            }
            return 0;
        }

        case '.': {
            if (both_vectors(left, right, &va, &vb)) {
                *sout = dot_product(va, vb);
                return 2;
            }
            return 0;
        }

        case '*': {
            if (!is_number(left) && is_number(right) && get_vector(left, &va)) {
                *vout = scale_vector(va, atof(right));
                strncpy(vout->name, "ans", NAME_LEN - 1);
                vout->name[NAME_LEN - 1] = '\0';
                vout->used = true;
                return 1;
            }
            if (is_number(left) && !is_number(right) && get_vector(right, &vb)) {
                *vout = scale_vector(vb, atof(left));
                strncpy(vout->name, "ans", NAME_LEN - 1);
                vout->name[NAME_LEN - 1] = '\0';
                vout->used = true;
                return 1;
            }
            return 0;
        }
    }

    return 0;
}

static void print_help(void) {
    puts("Commands:");
    puts("  name = x y z           (commas or spaces; z optional -> 0)");
    puts("  name = v1 + v2   |  name = v1 - v2");
    puts("  name = v * k     |  name = k * v");
    puts("  name = v1 x v2   |  name = v1 . v2");
    puts("  v1 + v2 | v1 - v2 | v * k | k * v | v1 x v2 | v1 . v2");
    puts("  name   | list | clear | quit");
}

int main(int argc, char **argv) {
    if (argc == 2 && strcmp(argv[1], "-h") == 0) {
        print_help();
        return 0;
    }

    clear_store();

    char line[256];
    puts("minimat> type -h for help");

    while (1) {
        printf("minimat> ");

        if (!fgets(line, sizeof(line), stdin)) {
            break;
        }

        trim_right(line);

        if (line[0] == '\0') {
            continue;
        }

        if (strcmp(line, "quit") == 0 || strcmp(line, "exit") == 0) {
            break;
        }

        if (strcmp(line, "help") == 0 || strcmp(line, "-h") == 0) {
            print_help();
            continue;
        }

        if (strcmp(line, "clear") == 0) {
            clear_store();
            puts("(cleared)");
            continue;
        }

        if (strcmp(line, "list") == 0) {
            list_vectors();
            continue;
        }

        char *eq = strstr(line, " = ");
        if (eq != NULL) {
            *eq = '\0';

            char name[NAME_LEN];
            if (sscanf(line, " %15s ", name) != 1) {
                puts("invalid left-hand side");
                continue;
            }

            Vector v;
            double s;
            int kind = eval_expression(eq + 3, &v, &s);

            if (kind == 0) {
                puts("invalid right-hand expression");
                continue;
            }

            if (kind == 2) {
                print_scalar(name, s);
                continue;
            }

            strncpy(v.name, name, NAME_LEN - 1);
            v.name[NAME_LEN - 1] = '\0';

            if (save_vector(v) == 0) {
                print_vector(v.name, v);
            } else {
                puts("store full (max 10)");
            }

            continue;
        }

        Vector vshow;
        if (get_vector(line, &vshow)) {
            print_vector(vshow.name, vshow);
            continue;
        }

        Vector vres;
        double sres;
        int kind = eval_expression(line, &vres, &sres);

        if (kind == 1) {
            print_vector("ans", vres);
            continue;
        }

        if (kind == 2) {
            print_scalar("ans", sres);
            continue;
        }

        puts("unrecognized input (type -h for help)");
    }

    puts("goodbye.");
    return 0;
}
