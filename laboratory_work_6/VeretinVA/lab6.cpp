#include "stdio.h"
#include "locale.h"
#include "math.h"

double factorial(int n) {
	double result = 1.0;
	for (int i = 2; i <= n; i++) {
		result = result * i;
	}
	return result;
}

double taylor_sin(double x, double eps, int n_max, int *used) {
	double term;
	double sum = 0.0;
	int n = 0;
	while (n < n_max) {
		term = pow(-1.0, n) * pow(x, 2.0 * n + 1.0) / factorial(2.0 * n + 1.0);
		sum += term;
		n++;
		if (fabs(term) < eps) break;
	}
	*used = n;
	return sum;
}

double taylor_cos(double x, double eps, int n_max, int* used) {
	double term;
	double sum = 0.0;
	int n = 0;
	while (n < n_max) {
		term = pow(-1.0, n) * pow(x, 2.0 * n) / factorial(2.0 * n);
		sum += term;
		n++;
		if (fabs(term) < eps) break;
	}
	*used = n;
	return sum;
}

double taylor_exp(double x, double eps, int n_max, int* used) {
	double term = x;
	double sum = 0.0;
	int n = 0;
	while (n < n_max) {
		term = pow(x, n) / factorial(n);
		sum += term;
		n++;
		if (fabs(term) < eps) break;
	}
	*used = n;
	return sum;
}

double taylor_arcsin(double x, double eps, int n_max, int* used) {
	double term = x;
	double sum = 0.0;
	int n = 0;
	while (n < n_max) {
		term = factorial(2.0*n) / (pow(4.0, n) * factorial(n) * factorial(n) * (2.0 * n + 1.0)) * pow(x, 2.0* n + 1.0);
		sum += term;
		n++;
		if (fabs(term) < eps) break;
	}
	*used = n;
	return sum;
}

void mode1(double (*f)(double, double, int, int*), double(*ref)(double), double x, double eps, int n) {
	int used;
	double mysum = (*f)(x, eps, n, &used);
	double etalon = (*ref)(x);
	printf("Эталонное значение: %.15f\n", etalon);
	printf("Оценка: %.15f\n", mysum);
	printf("Разница: %.15f\n", fabs(etalon - mysum));
	printf("Вычислено слагаемых: %d\n\n", used);
}

void mode2(double (*f)(double, double, int, int*), double(*ref)(double), double x, int n_max) {
	int used;
	double etalon = (*ref)(x);
	printf("Эталонное значение: %.15f\n\n", etalon);
	printf("Слагаемые\tОценка\t\tРазница\n");
	for (int n = 1; n <= n_max; n++) {
		double mysum = (*f)(x, 0.0, n, &used);
		printf("%d\t\t%.15f\t%.15f\n", n, mysum, fabs(mysum - etalon));
	}
	printf("\n");
}

int main() {
	setlocale(LC_CTYPE, "Russian");

	int mode = - 1;
	int func_choice;
	double x;
	double eps;
	int n;
	int n_max;

	double (*f)(double, double, int, int*) = NULL;
	double (*ref)(double) = NULL;

	while (mode != 0) {

		do {
			printf("Выберите режим (1 | 2), 0 - выход: ");
			scanf_s("%d", &mode);
		} while (mode < 0 || mode > 2);

		if (mode == 0) {
			break;
		}

		do {
			printf("Выберите функцию (sin - 1 | cos - 2 | exp - 3 | arcsin - 4): ");
			scanf_s("%d", &func_choice);
			printf("\n");
		} while (func_choice < 1 || func_choice > 4);

		switch (func_choice) {
		case 1: f = &taylor_sin; ref = &sin; break;
		case 2: f = &taylor_cos; ref = &cos; break;
		case 3: f = &taylor_exp; ref = &exp; break;
		case 4: f = &taylor_arcsin; ref = &asin; break;
		}

		do {
			printf("Введите x: ");
			scanf_s("%lf", &x);
		} while (func_choice == 4 && fabs(x) > 1);

		if (func_choice == 1 || func_choice == 2) {
			x = x * acos(-1.0) / 180;
		}

		if (mode == 1) {

			do {
				printf("Введите точность (от 0.000001): ");
				scanf_s("%lf", &eps);
			} while (eps <= 0.0);

			do {
				printf("Введите число слагаемых: ");
				scanf_s("%d", &n);
			} while (n < 1 || n > 1000);

			mode1(f, ref, x, eps, n);
		}
		else {
			do {
				printf("Введите число экспериментов: ");
				scanf_s("%d", &n_max);
			} while (n_max < 1 || n_max > 25);

			mode2(f, ref, x, n_max);
		}
	}
	return 0;
}
