#include <stdio.h>
#include <math.h>
#include "func.h"

int main(void) {
    int mode, f;
    double x;
    struct calc_result(*fn)(double, double, int) = NULL; // указатель на функцию
    const char* names[4] = {"sin(x)", "cos(x)", "exp(x)", "ln(1+x)"};

    while (1) {
        mode = read_mode();
        printf("\n");

        if (mode == 0) break;

        f = read_func();
        printf("\n");

        x = read_x();
        printf("\n");

        switch (f) {
        case 1: fn = sinn;  break; 
        case 2: fn = coss;  break;
        case 3: fn = expp;  break;
        case 4: fn = ln1pxx; break;
        }

        if (mode == 1) {
            double eps = read_eps();
            printf("\n");
            int n = read_terms();
            printf("\n");

            struct calc_result r = fn(x, eps, n);

            printf("Function: %s\n", names[f - 1]);
            printf("Exact value           - %.15g\n", r.exact);
            printf("Approximate value     - %.15g\n", r.approx);
            printf("Difference            - %.15g\n",
                fabs(r.approx - r.exact));
            printf("Number of terms       - %d\n", r.terms);

            if (f == 4 && (x <= -1.0 || x > 1.0)) {
                printf("Note: for ln(1+x) the series works for -1 < x <= 1\n");
            }
            printf("\n");
        }
        else {
            int nmax = read_nmax();
            printf("\n");

            double serial_eps = 1e-15;

            struct calc_result base = fn(x, serial_eps, 1);

            printf("Function: %s\n", names[f - 1]);
            printf("Exact value - %.15g\n", base.exact);
            printf("%4s | %18s | %12s\n", "N", "Estimate", "Difference");

            for (int i = 1; i <= nmax; ++i) {
                struct calc_result r = fn(x, serial_eps, i);
                printf("%4d | %18.12g | %12.6g\n",
                    i, r.approx, fabs(r.approx - r.exact));
            }

            if (f == 4 && (x <= -1.0 || x > 1.0)) {
                printf("Note: for ln(1+x) the series works for -1 < x <= 1\n");
            }

            printf("\n");
        }
    }

    return 0;
}