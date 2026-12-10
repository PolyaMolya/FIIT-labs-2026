#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct output {
	double res;
	double etl;
	int n;
};

struct output _sin(double x, int k, int n) 
{
	double buf[n], res, etl, e;
	int n1 = n;
	e = pow(10, k);
	etl = sin(x);

	x = fmod(x, 2.0*PI);
  if (x >  PI) x -= 2.0 * PI;
  if (x < -PI) x += 2.0 * PI;

  for (int i = 0; i < n; i++) buf[i] = 0;

  buf[0] = x;
  for (int i = 0; i < n-1; i++) {
  	buf[i+1] = buf[i] * -x * x / ((2.0 * (i+1)) * (2.0 * (i+1) + 1.0));
  	if (fabs(buf[i+1]) < e) {n1 = i+2; break;}
  }

  res = 0;
  for (int i = n-1; i >=0; i--) res += buf[i];

  res = round(res * pow(10, -k)) / pow(10, -k);
	
	struct output pt = {.res = res, .etl = etl, .n = n1};
  return pt;
}

struct output _cos(double x, int k, int n) 
{
	double buf[n], res, etl, e;
	int n1 = n;
	e = pow(10, k);
	etl = cos(x);

	x = fmod(x, 2.0*PI);
  if (x >  PI) x -= 2.0 * PI;
  if (x < -PI) x += 2.0 * PI;

  for (int i = 0; i < n; i++) buf[i] = 0;

  buf[0] = 1;
  for (int i = 0; i < n-1; i++) {
  	buf[i+1] = buf[i] * -x * x / ((2.0*(i+1)) * (2.0*(i+1) - 1.0));
  	if (fabs(buf[i+1]) < e) {n1 = i+2; break;}
  }
  
  res = 0;
  for (int i = n-1; i >=0; i--) res += buf[i];

  res = round(res * pow(10, -k)) / pow(10, -k);
  
  struct output pt = {.res = res, .etl = etl, .n = n1};
  return pt;
}

struct output _exp(double x, int k, int n) 
{
	double buf[n], res, etl, e, ax;
	int n1 = n;
	e = pow(10, k);
	ax = fabs(x);
	etl = exp(x);

  for (int i = 0; i < n; i++) buf[i] = 0;

  buf[0] = 1;
  for (int i = 0; i < n-1; i++) {
  	buf[i+1] = buf[i] * ax / (double)(i + 1);
  	if (fabs(buf[i+1]) < e) {n1 = i+2; break;}
  }
  
  res = 0;
  for (int i = n-1; i >=0; i--) res += buf[i];

  if (x < 0) res = 1.0 / res;

  res = round(res * pow(10, -k)) / pow(10, -k);

  struct output pt = {.res = res, .etl = etl, .n = n1};
  return pt;
}	

struct output _cth(double x, int k, int n)
{
	if (x == 0) printf("неопределенно\n\n");
	else
	{
		double sbuf[n], cbuf[n], ax, e, etl, res, sres, cres;
		int n1, n1s = n, n1c = n;
		e = pow(10, k);
		ax = fabs(x);
		etl = cosh(x) / sinh(x);

		for (int i = 0; i < n; i++) sbuf[i] = cbuf[i] = 0;

		sbuf[0] = ax;
    for (int i = 0; i < n - 1; i++) {
        double k = (double)(i + 1);
        sbuf[i+1] = sbuf[i] * ax * ax / ((2.0*k) * (2.0*k + 1.0));
        if (fabs(sbuf[i+1]) < e) { n1s = i + 2; break; }
    }
    sres = 0;
    for (int i = n - 1; i >= 0; i--) sres += sbuf[i];

    cbuf[0] = 1.0;
    for (int i = 0; i < n - 1; i++) {
        double k = (double)(i + 1);
        cbuf[i+1] = cbuf[i] * ax * ax / ((2.0*k - 1.0) * (2.0*k));
        if (fabs(cbuf[i+1]) < e) { n1c = i + 2; break; }
    }
    cres = 0;
    for (int i = n - 1; i >= 0; i--) cres += cbuf[i];

    res = cres/sres;
  	if (x < 0) res = -res;

  	if (n1s > n1c) n1 = n1s; else n1 = n1c;

  	res = round(res * pow(10, -k)) / pow(10, -k);

  	struct output pt = {.res = res, .etl = etl, .n = n1};
  	return pt;
	}
}

/***********************************************************************/

int vvod_v() 
{
	int v;
	for (;;) {
		printf("Выберите режим работы: \n");
		printf("1. Однократный расчет функции в заданной точке.\n");
		printf("2. Серийный эксперимент.\n");
		printf("0. Выход.\n");
		printf("Ваш выбор: ");
		if (scanf("%i", &v) != 1 || (v != 1 && v != 2 && v != 0)) {
			while (getchar() != '\n'); printf("ERROR\n\n");
		} else break;
	}
	scanf("%*[^\n]"); fgetc(stdin);
	return v;
}

int vvod_f()
{
	int f;
	for (;;) {
		printf("Выберите функцию: \n");
		printf("1. sin\n2. cos\n3. exp\n4. cth\n");
		printf("Ваш выбор: ");
		if (scanf("%i", &f) != 1 || (f < 1 || f > 4)) {
			while (getchar() != '\n'); printf("ERROR\n\n");
		} else break;
	}
	scanf("%*[^\n]"); fgetc(stdin);
	return f;
}

double vvod_x()
{
	double x; 
	for (;;) {
		printf("Введите x: ");
		if (scanf("%lf", &x) != 1) {
			while (getchar() != '\n'); printf("ERROR\n\n");
		} else break;
	}
	scanf("%*[^\n]"); fgetc(stdin);
	return x;
}

int vvod_e()
{
	int e;
	for (;;) {
		printf("Введите точность 10^(-x), -15 <= x <= -6: ");
		if (scanf("%i", &e) != 1 || (e < -15 || e > -6)) {
			while (getchar() != '\n'); printf("ERROR\n\n");
		} else break;
	}

	scanf("%*[^\n]"); fgetc(stdin);
	return e;
}

int vvod_n()
{
	int n;
	for (;;) {
		printf("Введите число элементов ряда (от 1 до 1000): ");
		if (scanf("%i", &n) != 1 || (n < 1 || n > 1000)) {
			while (getchar() != '\n'); printf("ERROR\n\n");
		} else break;
	}
	scanf("%*[^\n]"); fgetc(stdin);
	return n;
}

int vvod_m()
{
	int m;
	for (;;) {
		printf("Введите число экспериментов (от 1 до 25): ");
		if (scanf("%i", &m) != 1 || (m < 1 || m > 25)) {
			while (getchar() != '\n'); printf("ERROR\n\n");
		} else break;
	}
	scanf("%*[^\n]"); fgetc(stdin);
	return m;
}
/************************************************************************/

