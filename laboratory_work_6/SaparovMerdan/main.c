#include <stdio.h>
#include <math.h>
#include <locale.h>

#define PI 3.141592653589793

typedef double (*taylor_func)(double, int, double, int*);
typedef double (*math_func)(double);

double taylor_sin(double x, int n, double eps, int* used)
{
    double sum = 0.0, next = x;
    int i;
    for (i = 1; i <= n; i++)
    {
        sum = sum + next;
        if (eps > 0.0 && fabs(next) < eps) break;
        next = (-next * x * x) / ((2.0 * i) * (2.0 * i + 1.0));
    }
    if (used != NULL) *used = i;
    return sum;
}

double taylor_cos(double x, int n, double eps, int* used)
{
    double sum = 0.0, next = 1.0;
    int i;
    for (i = 1; i <= n; i++)
    {
        sum = sum + next;
        if (eps > 0.0 && fabs(next) < eps) break;
        next = (-next * x * x) / ((2.0 * i) * (2.0 * i - 1.0));
    }
    if (used != NULL) *used = i;
    return sum;
}

double taylor_exp(double x, int n, double eps, int* used)
{
    double sum = 0.0, next = 1.0;
    int i;
    for (i = 1; i <= n; i++)
    {
        sum = sum + next;
        if (eps > 0.0 && fabs(next) < eps) break;
        next = (next * x) / i;
    }
    if (used != NULL) *used = i;
    return sum;
}

double taylor_csc(double x, int n, double eps, int* used)
{
    return 1.0 / taylor_sin(x, n, eps, used);
}

double ref_csc(double x)
{
    return 1.0 / sin(x);
}

int main()
{
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");

    while (1)
    {
        int mode, func, n, used;
        double x, rad, eps, etal, otv, razn;
        taylor_func calc;
        math_func ref;

        printf("\n");
        printf("Выберите режим:\n");
        printf("1. Однократный расчёт функции в заданной точке\n");
        printf("2. Серийный эксперимент\n");
        printf("0. Выход\n");
        printf("Ваш выбор: ");
        if (scanf_s("%d", &mode) != 1 || (mode != 1 && mode != 2 && mode != 0))
        {
            printf("ERROR\n");
            while (getchar() != '\n');
            continue;
        }
        if (mode == 0) break;

        printf("\n");
        printf("Выберите функцию:\n");
        printf("1. sin(x)\n");
        printf("2. cos(x)\n");
        printf("3. exp(x)\n");
        printf("4. csc(x)\n");
        printf("Ваш выбор: ");
        if (scanf_s("%d", &func) != 1 || (func < 1 || func > 4))
        {
            printf("ERROR\n");
            while (getchar() != '\n');
            continue;
        }

        if (func == 1) { calc = taylor_sin; ref = sin; }
        if (func == 2) { calc = taylor_cos; ref = cos; }
        if (func == 3) { calc = taylor_exp; ref = exp; }
        if (func == 4) { calc = taylor_csc; ref = ref_csc; }

        printf("\n");
        if (func == 3) printf("Введите точку x: ");
        else printf("Введите угол x (в градусах): ");
        if (scanf_s("%lf", &x) != 1)
        {
            printf("ERROR\n");
            while (getchar() != '\n');
            continue;
        }

        if (func == 3) rad = x;
        else rad = x * PI / 180.0;

        if (func == 4 && fabs(sin(rad)) < 0.0001)
        {
            printf("В этой точке косеканс не определён\n");
            continue;
        }

        if (mode == 1)
        {
            printf("\n");
            printf("Введите точность вычисления (от 0.000001): ");
            if (scanf_s("%lf", &eps) != 1 || eps < 0.000001)
            {
                printf("ERROR\n");
                while (getchar() != '\n');
                continue;
            }
            printf("Введите число элементов ряда (от 1 до 1000): ");
            if (scanf_s("%d", &n) != 1 || (n < 1 || n > 1000))
            {
                printf("ERROR\n");
                while (getchar() != '\n');
                continue;
            }

            used = 0;
            etal = ref(rad);
            otv = calc(rad, n, eps, &used);
            razn = fabs(otv - etal);

            printf("\n");
            printf("Эталонное значение: %.15f\n", etal);
            printf("Вычисленная оценка: %.15f\n", otv);
            printf("Разница с эталоном: %.15f\n", razn);
            printf("Количество слагаемых: %d\n", used);
        }
        else
        {
            int nmax, i;
            printf("\n");
            printf("Введите число экспериментов (от 1 до 25): ");
            if (scanf_s("%d", &nmax) != 1 || (nmax < 1 || nmax > 25))
            {
                printf("ERROR\n");
                while (getchar() != '\n');
                continue;
            }

            etal = ref(rad);
            printf("\n");
            printf("Эталонное значение: %.15f\n\n", etal);
            printf("Слагаемых            Оценка                Разница\n");
            for (i = 1; i <= nmax; i++)
            {
                otv = calc(rad, i, -1.0, NULL);
                razn = fabs(otv - etal);
                printf("%-20d %-22.10f %.10f\n", i, otv, razn);
            }
        }
    }
    return 0;
}
