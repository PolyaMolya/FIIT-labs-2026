#include <iostream>
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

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
		//printf("%10.10lf\n", z);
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
	void(*message)(int, double, double, double, int);
	void(*message1)(void);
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
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the calculation accuracy (from 0.000001 and above)\n");
			double pogr = 0.0;
			scanf_s("%lf", &pogr);
			printf("Specify the number of elements in the series to perform the calculation (N - from 1 to 1000).\n");
			int N = 0;
			scanf_s("%i", &N);
			double ozenka = 0;
			int arr = 0;
			double sravn = sin(x);

			for (int i = 1;arr < N && N < 1001;i = i + 2) {
				if (arr % 2 == 0) {
					ozenka = ozenka + ostatok(x, i);
					arr++;
				}
				else {
					ozenka = ozenka - ostatok(x, i);
					arr++;
				}
				if (raznitsa(sravn, ozenka) < pogr) {
					break;
				}
			}
			double d = raznitsa(sravn, ozenka);
			message = Vivod;
			message(b, sravn, ozenka, d, arr);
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
			double ozenka = 0;
			int arr = 0;
			double sravn = cos(x);

			for (int i = 0;arr < N && N < 1001;i = i + 2) {
				if (i == 0) {
					ozenka = 1;
					arr++;
				}
				else if (arr % 2 == 0) {
					ozenka = ozenka + ostatok(x, i);
					arr++;
				}
				else {
					ozenka = ozenka - ostatok(x, i);
					arr++;
				}
				if (raznitsa(sravn, ozenka) < pogr) {
					break;
				}
			}
			double d = raznitsa(sravn, ozenka);
			message = Vivod;
			message(b, sravn, ozenka, d, arr);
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
			double ozenka = 0;
			int arr = 0;
			double sravn = exp(x);

			for (int i = 0;arr < N && N < 1001;i++) {

				if (i == 0) {
					ozenka = 1;
					arr++;
				}
				else {
					ozenka = ozenka + ostatok(x, i);
					arr++;
				}
				if (raznitsa(sravn, ozenka) < pogr) {
					break;
				}
			}
			double d = raznitsa(sravn, ozenka);
			message = Vivod;
			message(b, sravn, ozenka, d, arr);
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
			double ozenka = 3.141592653 / 2;
			int arr = 0;
			double sravn = acos(x);
			double arc = 0.0;
			for (int i = 1;arr < N && N < 1001 && x >= -1 && x <= 1;i = i + 2) {
				ozenka = ozenka - ostatokarc(x, i);
				if (raznitsa(sravn, ozenka) < pogr) {
					break;
				}
				arr++;
			}
			double d = raznitsa(sravn, ozenka);
			message = Vivod;
			message(b, sravn, ozenka, d, arr);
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
		double sravn = sin(x);
		double ozenka = 0.0;
		message = Vivod2;
		message(0, sravn, 0.0, 0.0, 0);
		for (int i = 1;arr <= NMax && NMax < 26;i = i + 2) {
			if (arr % 2 == 0) {
				ozenka = ozenka + ostatok(x, i);
				arr++;
			}
			else {
				ozenka = ozenka - ostatok(x, i);
				arr++;
			}
			double d = 0.0;
			printf("Addends = %i ;", arr);
			printf("Evaluation = %12.10lf ;", ozenka);
			d = raznitsa(ozenka, sravn);
			printf("Difference = %12.10lf\n", d);
		}
	}
	else if (b == 2) {
		printf("Specify the point x at which the value needs to be calculated.\n");
		double x = 0.0;
		scanf_s("%lf", &x);
		printf("Specify the number of experiments (NMax - from 1 to 25)\n");
		scanf_s("%i", &NMax);
		double sravn = cos(x);
		double ozenka = 0.0;
		message = Vivod2;
		message(0, sravn, 0.0, 0.0, 0);
		for (int i = 0;arr <= NMax && NMax < 26;i = i + 2) {
			if (i == 0) {
				ozenka = 1;
				arr++;
			}
			else if (arr % 2 == 0) {
				ozenka = ozenka + ostatok(x, i);
				arr++;
			}
			else {
				ozenka = ozenka - ostatok(x, i);
				arr++;
			}
			double d = 0.0;
			printf("Addends = %i ;", arr);
			printf("Evaluation = %12.10lf ;", ozenka);
			d = raznitsa(ozenka, sravn);
			printf("Difference = %12.10lf\n", d);
		}
	}
	else if (b == 3) {
		printf("Specify the point x at which the value needs to be calculated.\n");
		double x = 0.0;
		scanf_s("%lf", &x);
		printf("Specify the number of experiments (NMax - from 1 to 25)\n");
		scanf_s("%i", &NMax);
		double sravn = exp(x);
		double ozenka = 0.0;
		message = Vivod2;
		message(0, sravn, 0.0, 0.0, 0);
		for (int i = 0;arr <= NMax && NMax < 26;i++) {
			if (i == 0) {
				ozenka = 1;
				arr++;
			}
			else {
				ozenka = ozenka + ostatok(x, i);
				arr++;
			}
			double d = 0.0;
			printf("Addends = %i ;", arr);
			printf("Evaluation = %12.10lf ;", ozenka);
			d = raznitsa(ozenka, sravn);
			printf("Difference = %12.10lf\n", d);
		}
	}
	else if (b == 4) {
		printf("Specify the point x at which the value needs to be calculated.\n");
		double x = 0.0;
		scanf_s("%lf", &x);
		printf("Specify the number of experiments (NMax - from 1 to 25)\n");
		scanf_s("%i", &NMax);
		double sravn = acos(x);
		double ozenka = 3.141592653 / 2;
		message = Vivod2;
		message(0, sravn, 0.0, 0.0, 0);
		for (int i = 1;arr <= NMax && NMax < 26&&x<=1&&x>=-1;i = i + 2) {
			
			if (x == 1.0) {
				ozenka = 0.0;
				arr++;
			}
			else if (x == -1) {
            ozenka = 3.1415926535;
				arr++;
			}
			else {	
		    ozenka = ozenka - ostatokarc(x, i);
			arr++;
			}
			
			double d = 0.0;
			printf("Addends = %i ;", arr);
			printf("Evaluation = %12.10lf ;", ozenka);
			d = raznitsa(ozenka, sravn);
			printf("Difference = %12.10lf\n", d);
		}
	}
    }
	message1 = konets;
	message1();
}
