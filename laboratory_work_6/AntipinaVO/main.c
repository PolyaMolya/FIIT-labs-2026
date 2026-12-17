#include <stdio.h> 
#include <stdlib.h>
#include <math.h>
#include <locale.h>

double sumForward(double* terms, int u) {
	double total = 0;
	for (int i = 0; i < u; i++) {
		total += terms[i];
	}
	return total;
}
double sumBackward(double* terms, int u) {
	double total = 0;
	for (int i = 0; i < u; i++) {
		total += terms[u - 1 - i];
	}
	return total;
}
//arctg(x) = x − x³ / 3 + x⁵ / 5 − x⁷ / 7 + ...
int calcArctg(double* terms, int limit, double x, double eps) {
	terms[0] = x;
	int u = 1;
	if (eps > 0.0 && fabs(terms[0]) < eps) {
		return 1;
	}
	for (int i = 1;i < limit;i++) {
		terms[i] = (-1) * terms[i - 1] * x * x * (2 * i - 1) / (2 * i + 1);
		u++;
		if (eps > 0.0 && fabs(terms[i]) < eps) {
			break;
		}
	}
	return u;
}
//exp(x) = 1 + x + x² / 2!+ x³ / 3!+ ...
int calcExp(double* terms, int limit, double x, double eps) {
	terms[0] = 1.0;
	int u = 1;
	if (eps > 0.0 && fabs(terms[0]) < eps) {
		return 1;
	}
	for (int i = 1;i < limit;i++) {
		terms[i] = terms[i - 1] * x / i;
		u++;
		if (eps > 0.0 && fabs(terms[i]) < eps) {
			break;
		}
	}
	return u;
}
//(x) = x − x³ / 3!+ x⁵ / 5!− x⁷ / 7!+ ...
int calcSin(double* terms, int limit, double x, double eps) {
	terms[0] = x;
	int u = 1;
	if (eps > 0.0 && fabs(terms[0]) < eps) {
		return 1;
	}
	for (int i = 1;i < limit;i++) {
		terms[i] = (-1) * terms[i - 1] * x * x / ((2 * i) * (2 * i + 1));
		u++;
		if (eps > 0.0 && fabs(terms[i]) < eps) {
			break;
		}
	}
	return u;
}
//cos(x) = 1 − x² / 2!+ x⁴ / 4!− x⁶ / 6!+ ...
int calcCos(double* terms, int limit, double x, double eps) {
	terms[0] = 1.0;
	int u = 1;
	if (eps > 0.0 && fabs(terms[0]) < eps) {
		return 1;
	}
	for (int i = 1;i < limit;i++) {
		terms[i] = (-1) * terms[i - 1] * x * x / ((2 * i - 1) * (2 * i));
		u++;
		if (eps > 0.0 && fabs(terms[i]) < eps) {
			break;
		}
	}
	return u;
}
void runMenu() {
	while (1) {
		int mode, funcId;
		double x;
		int (*seriesFn)(double*, int, double, double);
		double (*exactFn)(double);
		printf("Выберите режим (0 - выход): ");
		scanf_s("%d", &mode);
		if (mode == 1) {
			printf(" Функции \n1 - sin\n2 - cos\n3 - exp\n4 - arctg\n");
			printf("Выберите функцию: ");
			scanf_s("%d", &funcId);
			switch (funcId) {
			case 1: {
				seriesFn = calcSin;
				exactFn = sin;
				break;
			}
			case 2: {
				seriesFn = calcCos;
				exactFn = cos;
				break;
			}
			case 3: {
				seriesFn = calcExp;
				exactFn = exp;
				break;
			}
			case 4: {
				seriesFn = calcArctg;
				exactFn = atan;
				break;
			}
			default:
				continue;
			}
			double eps;
			printf("Введите x: ");
			scanf_s("%lf", &x);
			if (funcId == 4 && fabs(x) > 1.0) {
				printf("Внимание: ряд arctg сходится только при |x| <= 1\n");
			}
			printf("Введите eps: ");
			scanf_s("%lf", &eps);
			if (eps < 0.000001) continue;
			int limit;
			printf("Введите размер массива: ");
			scanf_s("%d", &limit);
			if (limit > 1000 || limit < 1) {
				continue;
			}
			double* terms = (double*)malloc(limit * sizeof(double));
			int u = seriesFn(terms, limit, x, eps);
			double sumRev = sumBackward(terms, u);
			double sumFwd = sumForward(terms, u);
			double exact = exactFn(x);//указатель на настоящую функцию из math.h
			double errRev = fabs(sumRev - exact);
			double errFwd = fabs(sumFwd - exact);
			printf("\nЭталон = %.15lf\nСумма прямая = %.15lf Сумма обратная = %.15lf\nРазница = %.15lf Разница = %.15lf\nСлагаемых = %d\n\n",
				exact, sumFwd, sumRev, errFwd, errRev, u);
			free(terms);
		}
		else if (mode == 2) {
			printf("==== Функции ====\n1 - sin\n2 - cos\n3 - exp\n4 - arctg\n");
			printf("Выберите функцию: ");
			scanf_s("%d", &funcId);
			printf("Введите x: ");
			scanf_s("%lf", &x);
			switch (funcId) {
			case 1: {
				seriesFn = calcSin;
				exactFn = sin;
				break;
			}
			case 2: {
				seriesFn = calcCos;
				exactFn = cos;
				break;
			}
			case 3: {
				seriesFn = calcExp;
				exactFn = exp;
				break;
			}
			case 4: {
				seriesFn = calcArctg;
				exactFn = atan;
				break;
			}
			default:
				continue;
			}
			int expCount;
			printf("Введите число экспериментов: ");
			scanf_s("%d", &expCount);
			if (expCount >= 1 && expCount <= 25) {
				double exact = exactFn(x);
				double* terms = (double*)malloc(expCount * sizeof(double));
				printf("Эталон = %.15lf\n", exact);
				printf("\nслагаемых - сумма разница\n\n");
				for (int i = 1; i <= expCount;i++) {
					int u = seriesFn(terms, i, x, 0.0);
					double sumRev = sumBackward(terms, u);
					double errRev = fabs(sumRev - exact);
					printf("%d - %.15lf %.15lf\n", u, sumRev, errRev);
				}
				printf("\n");
				free(terms);
			}
			else continue;
		}
		else if (mode == 0) {
			break;
		}
		else continue;
	}
}
int main() {
	setlocale(LC_ALL, "");
	runMenu();
	return 0;
}