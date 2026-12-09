// Лабораторная работа 6. Ряды Тейлора.
// Гордеев Даниил

#include <stdio.h>
#include <math.h>

#ifdef _WIN32
#include <windows.h> // для русских букв в консоли Windows
#endif

// Члены рядов. i - номер члена, prev - предыдущий член.
// Следующий член получаем из предыдущего, чтобы не считать факториалы.

// sin x = x - x^3/3! + x^5/5! - ...
double sin_term(double x, int i, double prev)
{
    if (i == 0)
        return x;
    return prev * (-x * x) / ((2 * i) * (2 * i + 1));
}

// cos x = 1 - x^2/2! + x^4/4! - ...
double cos_term(double x, int i, double prev)
{
    if (i == 0)
        return 1;
    return prev * (-x * x) / ((2 * i - 1) * (2 * i));
}

// exp x = 1 + x + x^2/2! + x^3/3! + ...
double exp_term(double x, int i, double prev)
{
    if (i == 0)
        return 1;
    return prev * x / i;
}

// tg x = x + x^3/3 + 2x^5/15 + ...  (только для |x| < pi/2)
// Коэффициенты c[k] находим из формулы (tg x)' = 1 + tg^2 x
// Глобальный массив: коэффициенты считаются один раз и сохраняются между вызовами
double c[2002]; // c[k] - коэффициент при x^k; 2002, т.к. для N=1000 нужен c[2001] т.к. 2i+1 нужны только нечётые степени
int c_ready = 0; // 1 - коэффициенты уже посчитаны, флажок

double tg_term(double x, int i, double prev)
{
    if (c_ready == 0) {
        c[1] = 1;
        for (int k = 2; k < 2001; k++) {
            double s = 0;
            for (int j = 1; j < k; j++)
                s = s + c[j] * c[k - j];
            c[k + 1] = s / (k + 1);
        }
        c_ready = 1;
    }
    return c[2 * i + 1] * pow(x, 2 * i + 1);//pow это возведение в степень из математической библиотеки,получение i члена ряда
}

// Считает сумму ряда для обоих режимов.
// ref и term - указатели на функции.
// eps = 0 - считать все n членов (режим 2), иначе остановиться по точности.
// table = 1 - печатать таблицу (режим 2).
double taylor(double (*ref)(double), double (*term)(double, int, double),
              double x, double eps, int n, int table, int *used)
{
    double sum = 0;
    double t = 0;
    int i = 0;

    while (i < n) {
        t = term(x, i, t);
        sum = sum + t;
        i++;

        if (table == 1)
            printf("%-12d %-22.10f %.10e\n", i, sum, fabs(sum - ref(x)));

        if (eps > 0 && fabs(sum - ref(x)) < eps)
            break;
    }

    *used = i;
    return sum;
}

int main()
{
    int mode, choice, n, used;
    double x, eps, result;

    // указатели на выбранную функцию
    double (*ref)(double);// вызов эталонной функции
    double (*term)(double, int, double);

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    while (1) {
        printf("\n1 - однократный расчёт\n");
        printf("2 - серийный эксперимент\n");
        printf("0 - выход\n");
        printf("Режим: ");
        scanf("%d", &mode);

        if (mode == 0)
            break;
        if (mode != 1 && mode != 2) {
            printf("Нет такого режима\n");
            continue;
        }

        // выбор функции
        printf("1 - sin(x)\n2 - cos(x)\n3 - exp(x)\n4 - tg(x)\n");
        do {
            printf("Функция: ");
            scanf("%d", &choice);
        } while (choice < 1 || choice > 4);

        if (choice == 1) { ref = sin; term = sin_term; }
        if (choice == 2) { ref = cos; term = cos_term; }
        if (choice == 3) { ref = exp; term = exp_term; }
        if (choice == 4) { ref = tan; term = tg_term; }

        printf("x = ");
        scanf("%lf", &x);

        if (mode == 1) {
            do {
                printf("Точность (от 0.000001): ");
                scanf("%lf", &eps);
            } while (eps < 0.000001);

            do {
                printf("Число слагаемых N (1..1000): ");
                scanf("%d", &n);
            } while (n < 1 || n > 1000);

            result = taylor(ref, term, x, eps, n, 0, &used);

            printf("\nЭталон:     %.10f\n", ref(x));
            printf("Оценка:     %.10f\n", result);
            printf("Разница:    %.10e\n", fabs(result - ref(x)));
            printf("Слагаемых:  %d\n", used);
        } else {
            do {
                printf("Число экспериментов NMax (1..25): ");
                scanf("%d", &n);
            } while (n < 1 || n > 25);

            printf("\nЭталон: %.10f\n\n", ref(x));
            printf("Слагаемых    Оценка                 Разница\n");
            taylor(ref, term, x, 0, n, 1, &used);
        }
    }
    return 0;
}