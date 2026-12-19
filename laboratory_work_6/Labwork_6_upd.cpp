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


double stepen(double x, int k) {
	if (k == 0)
		return 1;
	double y = x;
	for (int i = 0; i < k - 1; i++) {
		x *= y;
	}
	return x;
}

double sinus(double x, double accur, int n, int& elem) {
	double* arr = (double*)malloc(sizeof(double) * n);
	for (int i = 0; i < n; i++)
		arr[i] = 0;
	arr[0] = x;
	while (x >= PI * 2)
		x -= round(PI * 2, accur);
	for (int i = 1; i < n; i++) {
		arr[i] = stepen(x, 2 * i + 1) * znak(i);
		for (int j = 2; j <= 2 * i + 1; j++) {
			arr[i] /= j;
		}
		elem = i;
		if (fabs(arr[i - 1] - arr[i]) <= accur && fabs(arr[i - 1] - arr[i]) > 0)
			break;
	}
	double res = 0.0;
	for (int i = n - 1; i >= 0; i--)
		res += arr[i];
	free(arr);
	return res;
}

double cosin(double x, double accur, int n, int& elem) {
	double* arr = (double*)malloc(sizeof(double) * n);
	for (int i = 0; i < n; i++)
		arr[i] = 0;
	arr[0] = 1;
	while (x >= PI * 2)
		x -= round(PI * 2, accur);
	for (int i = 1; i < n; i++) {
		arr[i] = stepen(x, 2 * i) * znak(i);
		for (int j = 2; j <= 2 * i; j++)
			arr[i] /= j;
		elem = i;
		if (fabs(arr[i - 1] - arr[i]) <= accur && fabs(arr[i - 1] - arr[i]) > 0)
			break;
	}
	double res = 0.0;
	for (int i = n - 1; i >= 0; i--)
		res += arr[i];
	free(arr);
	return res;
}

double ex(double x, double accur, int n, int& elem) {
	double* arr = (double*)malloc(sizeof(double) * n);
	for (int i = 0; i < n; i++)
		arr[i] = 0;
	arr[0] = 1;
	for (int i = 1; i < n; i++) {
		arr[i] = stepen(x, i);
		for (int j = 2; j <= i; j++)
			arr[i] /= j;
		elem = i;
		if (fabs(arr[i - 1] - arr[i]) <= accur && fabs(arr[i - 1] - arr[i]) > 0)
			break;
	}
	double res = 0.0;
	for (int i = n - 1; i >= 0; i--)
		res += arr[i];
	free(arr);
	return res;
}

double cotang(double x, double accur, int n, int& elem) {
	if (x == 0.0)
		return INFINITY;
	double sn = sinus(x, accur, n, elem);
	double cs = cosin(x, accur, n, elem);
	if (sn == 0.0)
		return INFINITY;
	return cs / sn;
}

double math_h_ctg(double x) {
	return 1.0 / tan(x);
}

int main() {
	int mode_select = 0;
	int func_select = 0;
	double x = 0.0;
	double accur = 0.0;
	int number_of_elem = 0;
	int num_elem[1] = { 0 };
	char c = '0';
	double (*func)(double, double, int, int&) = NULL;
	double (*math_h_func)(double) = NULL;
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
			math_h_func = sin;
			break;
		case(2):
			func = cosin;
			math_h_func = cos;
			break;
		case(3):
			func = ex;
			math_h_func = exp;
			break;
		case(4):
			func = cotang;
			math_h_func = math_h_ctg;
			break;
		}
		my_func_value = func(x, accur, number_of_elem, num_elem[0]);
		math_h_value = round(math_h_func(x), accur);
		printf("Math.h: %lf My func: %lf Diff: %lf, Number of elem: %i", math_h_value, my_func_value, fabs(math_h_value - my_func_value), num_elem[0] + 1);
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
			math_h_func = sin;
			break;
		case(2):
			func = cosin;
			math_h_func = cos;
			break;
		case(3):
			func = ex;
			math_h_func = exp;
			break;
		case(4):
			func = cotang;
			math_h_func = math_h_ctg;
			break;
		}
		math_h_value = math_h_func(x);
		printf("Math.h: %lf\n", math_h_value);
		printf("My func:\n");
		for (int i = 1; i < num_ser + 1; i++) {
			my_func_value = func(x, 0.0, i, num_elem[0]);
			printf("%i)%lf Diff: %lf\n", i, my_func_value, fabs(math_h_value - my_func_value));
		}
	}
}