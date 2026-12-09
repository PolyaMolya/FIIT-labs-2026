#include <stdio.h> 
#include <stdlib.h>
#include <math.h>

double sumPlus(double* arr, int count) {
	double sumplus = 0;
	for (int i = 0; i < count; i++) {
		sumplus += arr[i];
	}
	return sumplus;
}
double sumMinus(double* arr, int count) {
	double summinus = 0;
	for (int i = 0; i < count;i++) {
		summinus += arr[count - 1 - i];
	}
	return summinus;
}
int fcosh(double* arr, int n, double x, double eps) {
	arr[0] = 1.0;
	int count = 1;
	if (eps > 0.0 && fabs(arr[0]) < eps) {
		return 1;
	}
	for (int i = 1;i < n;i++) {
		arr[i] = arr[i - 1] * x * x / ((2 * i - 1) * (2 * i));
		count++;
		if (eps > 0.0 && fabs(arr[i]) < eps) {
			break;
		}
	}
	return count;
}
int fexp(double* arr, int n, double x, double eps) {
	arr[0] = 1.0;
	int count = 1;
	if (eps > 0.0 && fabs(arr[0]) < eps) {
		return 1;
	}
	for (int i = 1;i < n;i++) {
		arr[i] = arr[i - 1] * x / i;
		count++;
		if (eps > 0.0 && fabs(arr[i]) < eps) {
			break;
		}
	}
	return count;
}
int fsin(double* arr, int n, double x, double eps) {
	arr[0] = x;
	int count = 1;
	if (eps > 0.0 && fabs(arr[0]) < eps) {
		return 1;
	}
	for (int i = 1;i < n;i++) {
		arr[i] = (-1) * arr[i - 1] * x * x / ((2 * i) * (2 * i + 1));
		count++;
		if (eps > 0.0 && fabs(arr[i]) < eps) {
			break;
		}
	}
	return count;
}
int fcos(double* arr, int n, double x, double eps) {
	arr[0] = 1.0;
	int count = 1;
	if (eps > 0.0 && fabs(arr[0]) < eps) {
		return 1;
	}
	for (int i = 1;i < n;i++) {
		arr[i] = (-1) * arr[i - 1] * x * x / ((2 * i - 1) * (2 * i));
		count++;
		if (eps > 0.0 && fabs(arr[i]) < eps) {
			break;
		}
	}
	return count;
}
void vivod() {
	while (1) {
		int mode, functionpick;
		double arg;
		int (*myCalc)(double*, int, double, double);
		double (*mathCalc)(double);
		printf("Pick mode (0 - exit): ");
		scanf_s("%d", &mode);
		if (mode == 1) {
			printf("====Menu====\n1 - sin\n2 - cos\n3 - exp\n4 - cosh\n");
			printf("Pick function: ");
			scanf_s("%d", &functionpick);
			switch (functionpick) {
			case 1: {
				myCalc = fsin;
				mathCalc = sin;
				break;
			}
			case 2: {
				myCalc = fcos;
				mathCalc = cos;
				break;
			}
			case 3: {
				myCalc = fexp;
				mathCalc = exp;
				break;
			}
			case 4: {
				myCalc = fcosh;
				mathCalc = cosh;
				break;
			}
			default:
				continue;
			}
			double eps;
			printf("Enter arg: ");
			scanf_s("%lf", &arg);
			printf("Enter eps: ");
			scanf_s("%lf", &eps);
			if (eps < 0.000001) continue;
			int n;
			printf("Enter lenght of array: ");
			scanf_s("%d", &n);
			if (n > 1000 || n < 1) {
				continue;
			}
			double* arr = (double*)malloc(n * sizeof(double));
			int count = myCalc(arr, n, arg, eps);
			double sum1 = sumMinus(arr, count);
			double sum2 = sumPlus(arr, count);
			double etalon = mathCalc(arg);
			double razn1 = fabs(sum1 - etalon);
			double razn2 = fabs(sum2 - etalon);
			printf("\nEtalon = %.15lf\nSum from largest to smallest = %.15lf Sum from smallest to largest = %.15lf\nDifference = %.15lf Difference = %.15lf\nCount = %d\n\n", etalon, sum2, sum1, razn2, razn1, count);
			free(arr);
		}
		else if (mode == 2) {
			printf("====Menu====\n1 - sin\n2 - cos\n3 - exp\n4 - cosh\n");
			printf("Pick function: ");
			scanf_s("%d", &functionpick);
			printf("Enter arg: ");
			scanf_s("%lf", &arg);
			switch (functionpick) {
			case 1: {
				myCalc = fsin;
				mathCalc = sin;
				break;
			}
			case 2: {
				myCalc = fcos;
				mathCalc = cos;
				break;
			}
			case 3: {
				myCalc = fexp;
				mathCalc = exp;
				break;
			}
			case 4: {
				myCalc = fcosh;
				mathCalc = cosh;
				break;
			}
			default:
				continue;
			}
			int NMax;
			printf("Enter count of experiments: ");
			scanf_s("%d", &NMax);
			if (NMax >= 1 && NMax <= 25) {
				double etalon = mathCalc(arg);
				double* arr = (double*)malloc(NMax * sizeof(double));
				printf("Etalon = %.15lf\n", etalon);
				printf("\ncount - sum difference\n\n");
				for (int i = 1; i <= NMax;i++) {
					int count = myCalc(arr, i, arg, 0.0);
					double sum1 = sumMinus(arr, count);
					double razn1 = fabs(sum1 - etalon);
					printf("%d - %.15lf %.15lf\n", count, sum1, razn1);
				}
				printf("\n");
				free(arr);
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
	vivod();
	return 0;
}