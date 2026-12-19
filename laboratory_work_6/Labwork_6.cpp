#include "stdio.h"
#include "math.h"
#include "stdlib.h"
#define PI 3.14159265358979


//факториал
int fact(int n) {
	int res = 1;
	for (int i = 2; i <= n; i++)
		res *= i;
	return res;
}

//округление с заданной точностью
double round(double x, double accur) {
	int k = 1;
	while (accur <= 0.9) {
		k *= 10;
		accur *= 10.0;
	}
	k *= 10;
	x *= k;
	int num = (int)x;
	num = num % 10;
	int x1 = 0;
	if (num < 5) {
		x1 = (int)(x / 10.0);
	}
	else {
		x1 = (int)(x / 10.0 + 1);
	}
	return (double)x1 * 10.0 / k;
}

//степени -1
int znak(int i) {
	if (i % 2 == 0)
		return 1;
	return -1;
}

int accur_reached(double x, double accur) {
	int k = 1;
	while (accur <= 0.9) {
		k *= 10;
		accur *= 10.0;
	}
	x *= k;
	x = x;
	int num = (int)x;
	x = x - (double)num;
	if (x > 0.0)
		return 1;
	return 0;
}

double stepen(double x, int k) {
	if (k == 0)
		return 1;
	for (int i = 0; i < k; i++) {
		x *= x;
	}
	return x;
}

double sinus(double x, double accur, int n, int &elem) {
	double* arr = (double*)malloc(sizeof(double) * n);
	for (int i = 0; i < n; i++) 
		arr[i] = 0;
	arr[0] = x;
	while (x >= PI * 2)
		x -= round(PI * 2, accur);
	for (int i = 1; i < n; i++) {
		arr[i] = stepen(x, 2 * i + 1) * znak(i);
		for (int j = 1; j <= 2 * i + 1; j++)
			arr[i] /= j;
		elem = i;
		if (accur_reached(arr[i], accur))
			break;
	}
	double res = 0.0;
	for (int i = n - 1; i >= 0; i--)
		res += arr[i];
	free(arr);
	return res;
}

double cosin(double x, double accur, int n, int &elem) {
	double* arr = (double*)malloc(sizeof(double) * n);
	for (int i = 0; i < n; i++)
		arr[i] = 0;
	arr[0] = 1;
	while (x >= PI * 2)
		x -= round(PI * 2, accur);
	for (int i = 1; i < n; i++) {
		arr[i] = stepen(x, 2 * i) * znak(i);
		for (int j = 1; j <= 2 * i; j++)
			arr[i] /= j;
		elem = i;
		if (accur_reached(arr[i], accur))
			break;
	}
	double res = 0.0;
	for (int i = n - 1; i >= 0; i--)
		res += arr[i];
	free(arr);
	return res;
}

double ex(double x, double accur, int n, int &elem) {
	double* arr = (double*)malloc(sizeof(double) * n);
	for (int i = 0; i < n; i++)
		arr[i] = 0;
	arr[0] = 1;
	for (int i = 1; i < n; i++) {
		arr[i] = stepen(x, i);
		for (int j = 1; j <= i; j++)
			arr[i] /= j;
		elem = i;
		if (accur_reached(arr[i], accur))
			break;
	}
	double res = 0.0;
	for (int i = n - 1; i >= 0; i--)
		res += arr[i];
	free(arr);
	return res;
}

double cotang(double x, double accur, int n, int &elem) {
	if (x == 0)
		return INFINITY;
	return cosin(x, accur, n, elem) / sinus(x, accur, n, elem);
}

int main() {
	int mode_select = 0;
	int func_select = 0;
	double x = 0.0;
	double accur = 0.0;
	int number_of_elem = 0;
	int num_elem[1] = { 0 };
	char c = '0';
	double (*func)(double, double, int, int &) = sinus;
	double math_h_value = 0.0;
	double my_func_value = 0.0;
	int num_ser = 0;
	//выбор режима
	do {
		printf("Select mode:\n1)Single calculation\n2)Serial experiment\nEnter: ");
		scanf_s("%i", &mode_select);
		printf("\n");
		while ((c = getchar()) != '\n');
	} while (!(mode_select == 1 || mode_select == 2));
	switch (mode_select) {
		case(1):
			//выбор функции
			func_select = 0;
			do {
				printf("Select function:\n1)sin(x)\n2)cos(x)\n3)exp(x)\n4)ctg(x)\nEnter: ");
				scanf_s("%i", &func_select);
				printf("\n");
				while ((c = getchar()) != '\n');
			} while (!(func_select <= 4 && func_select >= 1));
			//задаём точку x
			do {
				printf("Enter x: ");
				scanf_s("%lf", &x);
				printf("\n");
				while ((c = getchar()) != '\n');
			} while (!(x || x == 0));
			//задаём точность
			do {
				printf("Enter calculation accuracy: ");
				scanf_s("%lf", &accur);
				printf("\n");
				while ((c = getchar()) != '\n');
			} while (accur > 0.000001 || accur == 0.0);
			//ввод числа эл-тов ряда
			do {
				printf("Enter number of elements: ");
				scanf_s("%i", &number_of_elem);
				printf("\n");
				while ((c = getchar()) != '\n');
			} while (!(number_of_elem >= 1 && number_of_elem <= 1000));
			//вывод и посчёт
			switch (func_select) {
			case(1):
				func = sinus;
				math_h_value = sin(x);
				break;
			case(2):
				func = cosin;
				math_h_value = cos(x);
				break;
			case(3):
				func = ex;
				math_h_value = exp(x);
				break;
			case(4):
				func = cotang;
				math_h_value = 1.0 / tan(x);
				break;
			}
			my_func_value = func(x, accur, number_of_elem, num_elem[0]);
			printf("Math.h: %lf My func: %lf Diff: %lf, Number of elem: %i", round(math_h_value, accur), my_func_value, round(math_h_value, accur) - my_func_value, num_elem[0]);
			break;
		case(2):
			//выбор функции
			func_select = 0;
			do {
				printf("Select function:\n1)sin(x)\n2)cos(x)\n3)exp(x)\n4)ctg(x)\nEnter: ");
				scanf_s("%i", &func_select);
				printf("\n");
				while ((c = getchar()) != '\n');
			} while (!(func_select <= 4 && func_select >= 1));
			//задаём точку x
			do {
				printf("Enter x: ");
				scanf_s("%lf", &x);
				printf("\n");
				while ((c = getchar()) != '\n');
			} while (!(x || x == 0));
			//задаём точность
			do {
				printf("Enter calculation accuracy: ");
				scanf_s("%lf", &accur);
				printf("\n");
				while ((c = getchar()) != '\n');
			} while (accur > 0.000001 || accur == 0.0);
			//ввод числа эл-тов ряда
			do {
				printf("Enter number of elements: ");
				scanf_s("%i", &number_of_elem);
				printf("\n");
				while ((c = getchar()) != '\n');
			} while (!(number_of_elem >= 1 && number_of_elem <= 1000));
			//ввод числа серий
			do {
				printf("Enter number of series: ");
				scanf_s("%i", &num_ser);
				printf("\n");
				while ((c = getchar()) != '\n');
			} while (!(num_ser >= 1 && num_ser <= 25));
			//вывод и посчёт
			switch (func_select) {
			case(1):
				func = sinus;
				math_h_value = sin(x);
				break;
			case(2):
				func = cosin;
				math_h_value = cos(x);
				break;
			case(3):
				func = ex;
				math_h_value = exp(x);
				break;
			case(4):
				func = cotang;
				math_h_value = 1.0 / tan(x);
				break;
			}
			printf("Math.h: %lf\n", math_h_value);
			printf("My func:\n");
			for (int i = 0; i < num_ser; i++)
				printf("%i)%lf\n", i + 1, func(x, accur, number_of_elem, num_elem[0]));
	}
}