#include <iostream>
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

struct labStruct {
	double currentValue;
	double differens;
	double ideal;
};

labStruct lab[1001];

void nachalo() {
	printf("Start programm\n");
}

void konets() {
	printf("End programm");
}



void Vivod(int a, double sravn, double ozenka, double raznitsa, int arr) {
	printf("Result:\n");
	if (a == 1) {
		printf("Function: sin(x)\n");
	}
	else if (a == 2) {
		printf("Function: cos(x)\n");
	}
	else if (a == 3) {
		printf("Function: exp(x)\n");
	}
	else if (a == 4) {
		printf("Function: arccos(x)\n");
	}
	printf("Reference value = %12.10lf\n", sravn);
	printf("Evaluation = %12.10lf\n", ozenka);
	printf("Difference = %12.10lf\n", raznitsa);
	printf("Addends = %i\n", arr);
}

void Vivod2(int a, double sravn, double ozenka, double raznitsa, int arr) {
	printf("Result:\n");
	printf("Reference value = %lf\n", sravn);
}

double ostatok(double chislo, int stepen) {
	double z = 1.0;
	for (int i = 1;i <= stepen;i++) {
		z = z * chislo / i;

	}
	return z;
}
double ostatokarc(double chislo, int stepen) {

	double z = 1.0;
	for (int i = 1;i <= stepen;i++) {
		if (i == stepen) {
			z = z * chislo / i;
		}
		else if (i % 2 == 0) {
			z = z * chislo / i;
		}
		else if (i == 1) {
			z = z * chislo * i;
		}
		else {
			z = z * chislo * (i - 2);
		}

	}

	return z;
}


double raznitsa(double sravn, double ozenka) {
	double x = 0.0;
	if (sravn > ozenka) {
		x = sravn - ozenka;
	}
	else {
		x = ozenka - sravn;
	}
	return x;
}

int main()
{
	//labStruct lab[1001];

	void(*message)(int, double, double, double, int);
	void(*message1)(void);
	double(*Func)(double, int);
	message1 = nachalo;
	message1();
	printf("Select the operating mode:\n1. A single calculation of the function at a given point.\n2. Serial experiment.\n");
	int a = 0;
	scanf_s("%i", &a);
	int b = 0;
	if (a == 1) {

		printf("Select a function:\n1. sin\n2. cos\n3. exp\n4. arccos\n");
		scanf_s("%i", &b);
		if (b == 1) {
			Func = ostatok;
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the calculation accuracy (from 0.000001 and above)\n");
			double pogr = 0.0;
			scanf_s("%lf", &pogr);
			printf("Specify the number of elements in the series to perform the calculation (N - from 1 to 1000).\n");
			int N = 0;
			scanf_s("%i", &N);
			lab[0].currentValue = 0;
			int arr = 0;
			lab[0].ideal = sin(x);
			lab[0].differens = raznitsa(lab[0].currentValue, lab[0].ideal);

			for (int i = 1; (arr < N) && (N < 1001) && (lab[arr].differens > pogr); i = i + 2) {
				arr++;
				if (arr % 2 == 0) {
					lab[arr].currentValue = lab[arr - 1].currentValue - Func(x, i);
				}
				else {
					lab[arr].currentValue = lab[arr - 1].currentValue + Func(x, i);
				}
				lab[arr].ideal = lab[arr - 1].ideal;
				lab[arr].differens = raznitsa(lab[arr].currentValue, lab[arr].ideal);				
			}
			
			message = Vivod;
			
			message(b, lab[arr].ideal, lab[arr].currentValue, lab[arr].differens, arr);
		}
		else if (b == 2) {
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the calculation accuracy (from 0.000001 and above)\n");
			double pogr = 0.0;
			scanf_s("%lf", &pogr);
			printf("Specify the number of elements in the series to perform the calculation (N - from 1 to 1000).\n");
			int N = 0;
			scanf_s("%i", &N);
			lab[0].currentValue = 0;
			int arr = 0;
			lab[0].ideal = cos(x);
			lab[0].differens = raznitsa(lab[0].currentValue, lab[0].ideal);
			Func = ostatok;
			for (int i = 0;(arr < N) &&( N < 1001) && (lab[arr].differens > pogr);i = i + 2) {
				arr++;
				if (i == 0) {
					lab[arr].currentValue = 1;
				}
				else if (arr % 2 == 0) {
					lab[arr].currentValue = lab[arr - 1].currentValue - Func(x, i);
				}
				else {
					lab[arr].currentValue = lab[arr - 1].currentValue + Func(x, i);
				}
				lab[arr].ideal = lab[arr - 1].ideal;
				lab[arr].differens = raznitsa(lab[arr].currentValue, lab[arr].ideal);
			}
			message = Vivod;
			message(b, lab[arr].ideal, lab[arr].currentValue, lab[arr].differens, arr);
		}
		else if (b == 3) {
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the calculation accuracy (from 0.000001 and above)\n");
			double pogr = 0.0;
			scanf_s("%lf", &pogr);
			printf("Specify the number of elements in the series to perform the calculation (N - from 1 to 1000).\n");
			int N = 0;
			scanf_s("%i", &N);
			lab[0].currentValue = 0;
			int arr = 0;
			lab[0].ideal = exp(x);
			lab[0].differens = raznitsa(lab[0].currentValue, lab[0].ideal);
			Func = ostatok;
			for (int i = 0;(arr < N) &&( N < 1001) && (lab[arr].differens > pogr);i++) {
				arr++;
				if (i == 0) {
					lab[arr].currentValue = 1;
				}
				else {
					lab[arr].currentValue = lab[arr - 1].currentValue + Func(x, i);
				}
				lab[arr].ideal = lab[arr - 1].ideal;
				lab[arr].differens = raznitsa(lab[arr].currentValue, lab[arr].ideal);
			}
			message = Vivod;
			message(b, lab[arr].ideal, lab[arr].currentValue, lab[arr].differens, arr);
		}
		else if (b == 4) {
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the calculation accuracy (from 0.000001 and above)\n");
			double pogr = 0.0;
			scanf_s("%lf", &pogr);
			printf("Specify the number of elements in the series to perform the calculation (N - from 1 to 1000).\n");
			int N = 0;
			scanf_s("%i", &N);
			lab[0].currentValue = 3.141592653 / 2;
			int arr = 0;
			lab[0].ideal = acos(x);
			lab[0].differens = raznitsa(lab[0].currentValue, lab[0].ideal);
			Func = ostatokarc;
			for (int i = 1;arr < N && N < 1001 && x >= -1 && x <= 1;i = i + 2) {
				arr++;
				if (x == 1.0) {
					lab[arr].currentValue = 0.0;
				}
				else if (x == -1) {
					lab[arr].currentValue = 3.1415926535;
				}
				else {
					lab[arr].currentValue = lab[arr - 1].currentValue - Func(x, i);			
				}
				lab[arr].ideal = lab[arr - 1].ideal;
				lab[arr].differens = raznitsa(lab[arr].currentValue, lab[arr].ideal);				
			}
			
			message = Vivod;
			message(b, lab[arr].ideal, lab[arr].currentValue, lab[arr].differens, arr);
		}

	}
	else if (a == 2) {
		printf("Select a function:\n1. sin\n2. cos\n3. exp\n4. arccos\n");
		scanf_s("%i", &b);
		int arr = 0;
		int NMax = 0;
		if (b == 1) {
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the number of experiments (NMax - from 1 to 25)\n");
			scanf_s("%i", &NMax);
			lab[0].currentValue = 0;
			int arr = 0;
			lab[0].ideal = sin(x);
			lab[0].differens = raznitsa(lab[0].currentValue, lab[0].ideal);
			message = Vivod2;
			message(0, lab[0].ideal, 0.0, 0.0, 0);
			Func = ostatok;
			for (int i = 1;arr < NMax && NMax < 26;i = i + 2) {
				arr++;
				if (arr % 2 == 0) {
					lab[arr].currentValue = lab[arr - 1].currentValue - Func(x, i);					
				}
				else {
					lab[arr].currentValue = lab[arr - 1].currentValue + Func(x, i);					
				}
				lab[arr].ideal = lab[arr - 1].ideal;
				lab[arr].differens = raznitsa(lab[arr].currentValue, lab[arr].ideal);
				printf("Addends = %i ;", arr);
				printf("Evaluation = %12.10lf ;", lab[arr].currentValue);				
				printf("Difference = %12.10lf\n", lab[arr].differens);
			}
		}
		else if (b == 2) {
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the number of experiments (NMax - from 1 to 25)\n");
			scanf_s("%i", &NMax);
			lab[0].currentValue = 0;
			int arr = 0;
			lab[0].ideal = cos(x);
			lab[0].differens = raznitsa(lab[0].currentValue, lab[0].ideal);
			message = Vivod2;
			message(0, lab[0].ideal, 0.0, 0.0, 0);
			Func = ostatok;
			for (int i = 0;arr < NMax && NMax < 26;i = i + 2) {
				arr++;
				if (i == 0) {
					lab[arr].currentValue = 1;					
				}
				else if (arr % 2 == 0) {
					lab[arr].currentValue = lab[arr - 1].currentValue - Func(x, i);					
				}
				else {
					lab[arr].currentValue = lab[arr - 1].currentValue + Func(x, i);					
				}
				lab[arr].ideal = lab[arr - 1].ideal;
				lab[arr].differens = raznitsa(lab[arr].currentValue, lab[arr].ideal);
				printf("Addends = %i ;", arr);
				printf("Evaluation = %12.10lf ;", lab[arr].currentValue);
				printf("Difference = %12.10lf\n", lab[arr].differens);
			}
		}
		else if (b == 3) {
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the number of experiments (NMax - from 1 to 25)\n");
			scanf_s("%i", &NMax);
			lab[0].currentValue = 0;
			int arr = 0;
			lab[0].ideal = exp(x);
			lab[0].differens = raznitsa(lab[0].currentValue, lab[0].ideal);
			message = Vivod2;
			message(0, lab[0].ideal, 0.0, 0.0, 0);
			Func = ostatok;
			for (int i = 0;arr <= NMax && NMax < 26;i++) {
				arr++;
				if (i == 0) {
					lab[arr].currentValue = 1;
				}
				else {
					lab[arr].currentValue = lab[arr - 1].currentValue + Func(x, i);
				}
				lab[arr].ideal = lab[arr - 1].ideal;
				lab[arr].differens = raznitsa(lab[arr].currentValue, lab[arr].ideal);
				printf("Addends = %i ;", arr);
				printf("Evaluation = %12.10lf ;", lab[arr].currentValue);
				printf("Difference = %12.10lf\n", lab[arr].differens);
			}
		}
		else if (b == 4) {
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the number of experiments (NMax - from 1 to 25)\n");
			scanf_s("%i", &NMax);
			lab[0].currentValue = 3.141592653 / 2;
			int arr = 0;
			lab[0].ideal = acos(x);
			lab[0].differens = raznitsa(lab[0].currentValue, lab[0].ideal);
			message = Vivod2;
			message(0, lab[0].ideal, 0.0, 0.0, 0);
			Func = ostatokarc;
			for (int i = 1;arr < NMax && NMax < 26 && x <= 1 && x >= -1;i = i + 2) {
				arr++;
				if (x == 1.0) {
					lab[arr].currentValue = 0.0;		
				}
				else if (x == -1) {
					lab[arr].currentValue = 3.1415926535;		
				}
				else {
					lab[arr].currentValue = lab[arr - 1].currentValue - Func(x, i);		
				}
				lab[arr].ideal = lab[arr - 1].ideal;
				lab[arr].differens = raznitsa(lab[arr].currentValue, lab[arr].ideal);
				printf("Addends = %i ;", arr);
				printf("Evaluation = %12.10lf ;", lab[arr].currentValue);
				printf("Difference = %12.10lf\n", lab[arr].differens);
			}
		}
	}
	message1 = konets;
	message1();
}