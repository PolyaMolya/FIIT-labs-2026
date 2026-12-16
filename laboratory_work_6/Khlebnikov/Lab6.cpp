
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

int factfact(int a) {
	int y = 1;
	if (a > 1&&a%2==0) {
		for (int i = 2;i < a;i=i+2) {
			y = y * i;
		}
	}
	else if (a > 1) {
		for (int i = 1;i < a;i = i + 2) {
			y = y * i;
		}
	}
	
	return y;
	
}
int fact(int a) {
	int y = 1;
	if (a > 1) {
		for (int i = 1;i < a;i++) {
			y = y * i;
		}
	}
	return y;
}
double stepen(double chislo, int stepenx) {
	double x = chislo;
	for (int i = 1;i < stepenx;i++) {
		x = x * chislo;
	}
	
	return x;
}
int main()
{
	void(*message)(void);
	message = nachalo;
	message();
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
			for (int i = 1;arr < N&&N<1001&&pogr>0.0000009&&x<=1&&x>=-1;i=i+2) {
				
				if (arr % 2 == 0) {
					if (stepen(x, i) / fact(i) < pogr) {
						break;
					}
					ozenka = ozenka + stepen(x, i) / fact(i);
					arr++;
					
				}
				else {
					if (stepen(x, i) / fact(i) < pogr) {
						break;
					}
					ozenka = ozenka - stepen(x, i)/fact(i);
					arr++;
				}
			}
			double sravn = sin(x);
			double raznitsa = 0;
			if(sravn>ozenka){
				raznitsa = sravn - ozenka;
			}
			else {
				raznitsa = ozenka- sravn;
			}

			

			printf("Result:\n");
			printf("Function: sin(x)\n");
			printf("Reference value = %lf\n", sravn);
			printf("Evaluation = %lf\n", ozenka);
			printf("Difference = %lf\n", raznitsa);
			printf("Addends = %i\n", arr);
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
			for (int i = 0;arr < N && N < 1001 && pogr>0.0000009 && x <= 1 && x >= -1;i = i + 2) {

				if (i == 0) {
					ozenka = 1;
					arr++;
				}
				else if(arr%2==0) {
					if (stepen(x, i) / fact(i) < pogr) {
						break;
					}
					ozenka = ozenka + stepen(x, i) / fact(i);
					arr++;

				}
				else {
                if (stepen(x, i) / fact(i) < pogr) {
						break;
				}
			    ozenka = ozenka - stepen(x, i) / fact(i);
				arr++;
				}
			}
			double sravn = cos(x);
			double raznitsa = 0;
			if (sravn > ozenka) {
				raznitsa = sravn - ozenka;
			}
			else {
				raznitsa = ozenka - sravn;
			}
			printf("Result:\n");
			printf("Function: cos(x)\n");
			printf("Reference value = %lf\n", sravn);
			printf("Evaluation = %lf\n", ozenka);
			printf("Difference = %lf\n", raznitsa);
			printf("Addends = %i\n", arr);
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
			for (int i = 0;arr < N && N < 1001 && pogr>0.0000009;i = i++) {

				if (i == 0) {
					ozenka = 1;
					arr++;
				}
				else  {
					if (stepen(x, i) / fact(i) < pogr) {
						break;
					}
					ozenka = ozenka + stepen(x, i) / fact(i);
					arr++;

				}
				printf("Evaluation = %lf\n", ozenka);
			}
			double sravn = exp(x);
			double raznitsa = 0;
			if (sravn > ozenka) {
				raznitsa = sravn - ozenka;
			}
			else {
				raznitsa = ozenka - sravn;
			}
			printf("Result:\n");
			printf("Function: exp(x)\n");
			printf("Reference value = %lf\n", sravn);
			printf("Evaluation = %lf\n", ozenka);
			printf("Difference = %lf\n", raznitsa);
			printf("Addends = %i\n", arr);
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
		double ozenka = 0;
		int arr = 0;
		for (int i = 0;arr < N && N < 1001 && pogr>0.0000009 && x <= 1 && x >= -1;i++) {
			double z = factfact(2 * i - 1);
			double y = factfact(2 * i);
			if (i == 0) {
				ozenka = 3.14159/2;
				
			}
			else  {
				if ((z / y ) * stepen(x, 2 * i) < pogr||stepen(x,2*i)<0.000002||factfact(2*i)<0) {
					break;
				}
				ozenka = ozenka - z/y*stepen(x,2*i);
				arr++;

			}
			
		}
		double sravn = acos(x);
		double raznitsa = 0;
		if (sravn > ozenka) {
			raznitsa = sravn - ozenka;
		}
		else {
			raznitsa = ozenka - sravn;
		}
		printf("Result:\n");
		printf("Function: arccos(x)\n");
		printf("Reference value = %lf\n", sravn);
		printf("Evaluation = %lf\n", ozenka);
		printf("Difference = %lf\n", raznitsa);
		printf("Addends = %i\n", arr);
		}
	}

	else if (a == 2) {
	int arr = 0;
	int NMax = 0;
		printf("Select a function:\n1. sin\n2. cos\n3. exp\n4. arccos\n");
		int b = 0;
		scanf_s("%i", &b);
		if (b == 1) {
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the number of experiments (NMax — from 1 to 25)\n");
			scanf_s("%i", &NMax);
			long double sravn = sin(x);
			printf("Result:\n");
			printf("Reference value = %lf\n", sravn);
			
			long double ozenka = 0.0L;
			for (int i = 1;arr < NMax && NMax < 26 &&  x <= 1 && x >= -1;i = i + 2) {

				if (arr % 2 == 0) {
					if (fact(i)<0||stepen(x,i)<0.0000001) {
						break;
					}
					ozenka = ozenka + stepen(x, i) / fact(i);
					arr++;

				}
				else {
					if (fact(i) < 0 || stepen(x, i) < 0.000001) {
						break;
					}
					ozenka = ozenka - stepen(x, i) / fact(i);
					arr++;
				}
				long double raznitsa = 0.0;
				printf("Addends = %i ;", arr);
				printf("Evaluation = %lf ;", ozenka);
				if (sravn > ozenka) {
					raznitsa = sravn - ozenka;
				}
				else {
					raznitsa = ozenka - sravn;
				}
				printf("Difference = %lf\n", raznitsa);
			}
		}
		else if (b == 2) {
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the number of experiments (NMax — from 1 to 25)\n");
			scanf_s("%i", &NMax);
			double sravn = cos(x);
			printf("Reference value = %lf\n", sravn);
			long double ozenka = 0.0L;
			for (int i = 0;arr < NMax && NMax < 26 && x <= 1 && x >= -1;i = i + 2) {
				if (i == 0) {
					ozenka = 1.0;
					arr++;
				}
				else if (arr % 2 == 0) {
					if (fact(i) < 0 || stepen(x, i) < 0.0000001) {
						break;
					}
					ozenka = ozenka + stepen(x, i) / fact(i);
					arr++;

				}
				else {
					if (fact(i) < 0 || stepen(x, i) < 0.000001) {
						break;
					}
					ozenka = ozenka - stepen(x, i) / fact(i);
					arr++;
				}
				long double raznitsa = 0.0;
				printf("Addends = %i ;", arr);
				printf("Evaluation = %lf ;", ozenka);
				if (sravn > ozenka) {
					raznitsa = sravn - ozenka;
				}
				else {
					raznitsa = ozenka - sravn;
				}
				printf("Difference = %lf\n", raznitsa);
			}
		}
		else if (b == 3) {
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the number of experiments (NMax — from 1 to 25)\n");
			scanf_s("%i", &NMax);
			double sravn = exp(x);
			printf("Reference value = %lf\n", sravn);
			long double ozenka = 0.0L;
			for (int i = 0;arr < NMax && NMax < 26  ;i++) {
				if (i == 0) {
					ozenka = 1;
					arr++;
				}
				else  {
					if (fact(i) < 0 || stepen(x, i) < 0.0000001) {
						break;
					}
					ozenka = ozenka + stepen(x, i) / fact(i);
					arr++;

				}
				
				long double raznitsa = 0.0;
				printf("Addends = %i ;", arr);
				printf("Evaluation = %lf ;", ozenka);
				if (sravn > ozenka) {
					raznitsa = sravn - ozenka;
				}
				else {
					raznitsa = ozenka - sravn;
				}
				printf("Difference = %lf\n", raznitsa);
			}
		}
		else if (b == 4) {
			printf("Specify the point x at which the value needs to be calculated.\n");
			double x = 0.0;
			scanf_s("%lf", &x);
			printf("Specify the number of experiments (NMax — from 1 to 25)\n");
			scanf_s("%i", &NMax);
			double sravn = exp(x);
			printf("Reference value = %lf\n", sravn);
			long double ozenka = 0.0L;
			for (int i = 0;arr < NMax && NMax < 26 && x <= 1 && x >= -1;i++) {

				double z = factfact(2 * i - 1);
				double y = factfact(2 * i);
				if (i == 0) {
					ozenka = 3.141592 / 2;
				}

				else {
					if (factfact(2*i) < 0 || stepen(x, 2*i) < 0.0000001) {
						break;
					}
					ozenka = ozenka - z/y*stepen(x, 2*i);
					arr++;

				}
				
				long double raznitsa = 0.0;
				printf("Addends = %i ;", arr);
				printf("Evaluation = %lf ;", ozenka);
				if (sravn > ozenka) {
					raznitsa = sravn - ozenka;
				}
				else {
					raznitsa = ozenka - sravn;
				}
				printf("Difference = %lf\n", raznitsa);
			}
		}
		if (arr < NMax) {
			printf("The number of experiments cannot be increased due to the technical limitations of the program\n");
		}
	}



	message = konets;
	message();

}

