#include <stdio.h>
#include <math.h>
#include <locale.h>

#define pi 3.141592653589793
typedef double (*taylor_func)(double, int, double, int*);//принимают x, число членов n, точность eps и указатель на счётчик
typedef double (*math_func)(double);

void mode_single(taylor_func, math_func, double);
void mode_series(taylor_func, math_func, double);
double taylor_sin(double, int, double, int*);
double taylor_cos(double, int, double, int*);
double taylor_exp(double, int, double, int*);
double taylor_ln(double, int, double, int*);


int main() {
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");
    double x;
    int choise;
    int mode;

    printf("\nВыберите режим:\n1. Расчёт функции в заданной точке\n2. Серийный эксперимент\n\n");
    if (scanf_s("%i", &mode) != 1 || (mode != 1 && mode != 2)) {
        printf("Неверный режим.\n");
        return 0;
    }

    printf("\nВыберите функцию:\n1. sin(x)\n2. cos(x)\n3. exp(x)\n4. ln(1+x)\n\n");
    if (scanf_s("%i", &choise) != 1) {
        printf("Ошибка ввода.\n");
        return 0;
    }


    taylor_func calc;
    math_func mathcalc;


    switch (choise) {
    case 1: calc = taylor_sin; mathcalc = sin; break;
    case 2: calc = taylor_cos; mathcalc = cos; break;
    case 3: calc = taylor_exp; mathcalc = exp; break;
    case 4: calc = taylor_ln; mathcalc = log1p; break;
    default:
        printf("Неверный выбор функции.\n");
        return 0;
    }

    if (choise == 1 || choise == 2) {
        printf("\nВведите угол x (в градусах):\n");

    }
    else if (choise == 4) {
        printf("\nВведите точку x (-1 < x <= 1):\n");
    }

    else {
        printf("\nВведите точку x:\n");
    }

    if (scanf_s("%lf", &x) != 1) {
        printf("Ошибка ввода.\n");
        return 0;
    }

    if (choise == 1 || choise == 2) {
        x = x * pi / 180.0;
        x = fmod(x, 2 * pi);
    }

    if (mode == 1) {
        mode_single(calc, mathcalc, x);
    }
    else {
        mode_series(calc, mathcalc, x);
    }
    return 0;
}


void mode_single(taylor_func calc, math_func mathcalc, double x) {
    int n;
    double eps;
    int used = 0;

    printf("\nВведите точность вычисления (меньше 0.000001):\n");

    if (scanf_s("%lf", &eps) != 1 || eps > 0.000001) {
        printf("Неверная точность.\n");
        return;
    }

    printf("Введите число элементов ряда n (от 1 до 1000):\n");
    if (scanf_s("%i", &n) != 1 || n < 1 || n > 1000) {
        printf("Неверное n.\n");
        return;
    }

    double etal = mathcalc(x);
    double otv = calc(x, n, eps, &used);
    double razn = fabs(otv - etal);

    printf("\nЭталонное значение: %.15f\nВычислительная оценка: %.10f\nРазница с эталоном: %.15f\nКоличество слагаемых: %i\n", etal, otv, razn, used);
}

void mode_series(taylor_func calc, math_func mathcalc, double x) {
    int nmax;

    printf("\nВведите число экспериментов (от 1 до 25):\n");
    if (scanf_s("%i", &nmax) != 1 || nmax < 1 || nmax > 25) {
        printf("Неверное число экспериментов.\n");
        return;
    }

    double etal = mathcalc(x);

    printf("\nЭталонное значение: %.15f\n\n", etal);
    printf("Количество слагаемых     Вычисленная оценка     Разница с эталоном\n");

    for (int i = 1; i <= nmax; i++) {
        double otv = calc(x, i, -1.0, NULL);
        double razn = fabs(otv - etal);
        printf("%-22d %-22.10f %-.10f\n", i, otv, razn);
    }
}

double taylor_sin(double x, int n, double eps, int* count) {
    double total = 0.0;
    double next = x;
    int used = 0;
    for (int i = 1; i <= n; i++) {
        total += next;
        used = i;

        if (eps > 0.0 && fabs(next) < eps) {
            break;
        }

        next = (-next * x * x) / ((2.0 * i) * (2.0 * i + 1.0));
    }
    if (count != NULL) *count = used;
    return total;
}

double taylor_cos(double x, int n, double eps, int* count) {
    double total = 0.0;
    double next = 1;
    int used = 0;
    for (int i = 1; i <= n; i++) {
        total += next;
        used = i;

        if (eps > 0.0 && fabs(next) < eps) {
            break;
        }

        next = (-next * x * x) / ((2.0 * i) * (2.0 * i - 1.0));
    }
    if (count != NULL) *count = used;
    return total;
}


double taylor_exp(double x, int n, double eps, int* count) {
    double total = 0.0;
    double next = 1;
    int used = 0;
    for (int i = 1; i <= n; i++) {
        total += next;
        used = i;

        if (eps > 0.0 && fabs(next) < eps) {
            break;
        }

        next = (next * x) / i;
    }
    if (count != NULL) *count = used;
    return total;
}

double taylor_ln(double x, int n, double eps, int* count) {
    double total = 0.0;
    double next = x;
    int used = 0;
    for (int i = 1; i <= n; i++) {
        total += next;
        used = i;

        if (eps > 0.0 && fabs(next) < eps) {
            break;
        }

        next = (-next * x * i) / (i + 1.0);
    }
    if (count != NULL) *count = used;
    return total;
}
