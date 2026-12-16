#include <stdio.h>
#include <math.h>
#include "func.h"

#define PI 3.14159265358979323846
#define TWO_PI (2.0 * PI)

static void clear_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static double ugol(double x) { //приводит угол к [-pi, pi], чтобы ряд сходился быстрее
    x = fmod(x, TWO_PI); // число в диапазоне (-2π, 2π)
    if (x > PI)  x -= TWO_PI;
    if (x < -PI) x += TWO_PI;
    return x;
}

// sin(x) = x − x³/3! + x⁵/5! − x⁷/7! + …

struct calc_result sinn(double x, double eps, int max_terms) {
    double xx = ugol(x);
    double sum = 0.0;
    double term = xx; // текущее слагаемое
    int used = 0; // счетчик слагаемых

    for (int i = 0; i < max_terms; ++i) {
        sum += term;
        used = i + 1;
        if (fabs(term) < eps) break;
        term *= -xx * xx / ((2.0 * i + 2.0) * (2.0 * i + 3.0));
    }
   
    struct calc_result r = { sum, sin(x), used };
    return r;
}

// sin(x) = x − x³/3! + x⁵/5! − …

struct calc_result coss(double x, double eps, int max_terms) {
    double xx = ugol(x);
    double sum = 0.0;
    double term = 1.0;
    int used = 0;

    for (int i = 0; i < max_terms; ++i) {
        sum += term;
        used = i + 1;
        if (fabs(term) < eps) break;
        term *= -xx * xx / ((2.0 * i + 1.0) * (2.0 * i + 2.0));
    }

    struct calc_result r = { sum, cos(x), used };
    return r;
}

// e^x = 1 + x + x²/2! + x³/3! + x⁴/4! + …
// e^(-x) = 1/e^x

struct calc_result expp(double x, double eps, int max_terms) {
    double ax = fabs(x); 
    double sum = 0.0;
    double term = 1.0;
    int used = 0;

    for (int i = 0; i < max_terms; ++i) {
        sum += term;
        used = i + 1;
        if (fabs(term) < eps) break;
        term *= ax / (double)(i + 1);
    }
    if (x < 0.0) sum = 1.0 / sum;

    struct calc_result r = { sum, exp(x), used };
    return r;
}

// ln(1 + x) = x − x²/2 + x³/3 − x⁴/4 + x⁵/5 − …

struct calc_result ln1pxx(double x, double eps, int max_terms) {
    struct calc_result r;

    if (x <= -1.0 || x > 1.0) {
        r.approx = NAN;
        if (x > -1.0) r.exact = log(1.0 + x); 
        else r.exact = NAN;
        r.terms = 0;
        return r;
    }

    double sum = 0.0;
    double term = x;
    int used = 0;

    for (int n = 1; n <= max_terms; ++n) {
        sum += term;
        used = n;

        if (fabs(term) < eps) break;
        term *= -x * (double)n / (double)(n + 1);
    }

    r.approx = sum;
    r.exact = log(1.0 + x);
    r.terms = used;
    return r;
}

int read_mode(void) {
    int v;
    while (1) {
        printf("Select mode (0 - exit, 1 - single calculation, 2 - series): ");
        if (scanf_s("%d", &v) == 1 && (v == 0 || v == 1 || v == 2)) {
            clear_line();
            return v;
        }
        clear_line();
        printf("Input error\n");
    }
}

int read_func(void) {
    int f;
    while (1) {
        printf("Select function:\n");
        printf("1 - sin(x)\n2 - cos(x)\n3 - exp(x)\n4 - ln(1+x)\n");
        printf("Your choice: ");
        if (scanf_s("%d", &f) == 1 && f >= 1 && f <= 4) {
            clear_line();
            return f;
        }
        clear_line();
        printf("Input error\n");
    }
}

double read_x(void) {
    double x;
    while (1) {
        printf("Enter x: ");
        if (scanf_s("%lf", &x) == 1) {
            clear_line();
            return x;
        }
        clear_line();
        printf("Input error\n");
    }
}

double read_eps(void) {
    double eps;
    while (1) {
        printf("Enter precision (not less than 0.000001): ");
        if (scanf_s("%lf", &eps) == 1 && eps >= 1e-6 && eps <= 1.0) {
            clear_line();
            return eps;
        }
        clear_line();
        printf("Input error\n");
    }
}

int read_terms(void) {
    int n;
    while (1) {
        printf("Enter number of series terms (1..1000): ");
        if (scanf_s("%d", &n) == 1 && n >= 1 && n <= 1000) {
            clear_line();
            return n;
        }
        clear_line();
        printf("Input error\n");
    }
}

int read_nmax(void) {
    int n;
    while (1) {
        printf("Enter number of experiments (1..25): ");
        if (scanf_s("%d", &n) == 1 && n >= 1 && n <= 25) {
            clear_line();
            return n;
        }
        clear_line();
        printf("Input error\n");
    }
}