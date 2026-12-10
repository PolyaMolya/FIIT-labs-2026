#include <stdio.h>
#include <math.h>

#include "func.h"

struct output {
	double res;
	double etl;
	int n;
};

int main()
{
	int v, f, n, m, e;
	double x, res;
	struct output (*ptr_func) (double, int , int);

	for (;;)
	{
		v = vvod_v(); printf("\n"); if (v == 0) return 0;
		f = vvod_f(); printf("\n");
		x = vvod_x(); printf("\n");

		switch(f) {
		case 1: ptr_func = _sin; break;
		case 2: ptr_func = _cos; break;
		case 3: ptr_func = _exp; break;
		case 4: ptr_func = _cth; break;
		}

		switch(v) 
		{
		case 1: 
			e = vvod_e(); printf("\n"); 
			n = vvod_n(); printf("\n");
			struct output pt1 = ptr_func(x, e, n); 
			printf("Вывод:\n");
			printf("Эталонное значение    - %.16f\n", pt1.etl);
			printf("Приближенное значение - %.16f\n", pt1.res);
			printf("Разница               - %.16f\n", fabs(pt1.res - pt1.etl));
			printf("Кол-во слагаемых      - %i\n\n", pt1.n);
			break;
		case 2: 
			e = -15;
			m = vvod_m(); printf("\n");
			struct output pt2 = ptr_func(x, e, 1);
			printf("Эталонное значение - %.15f\n", pt2.etl);
			for (int i = 1; i <= m; i++) {
				struct output pt2 = ptr_func(x, e, i);
				printf("%2i | %18.15f | %2.15f\n", i, pt2.res, fabs(pt2.res-pt2.etl));
			}
			printf("\n");
			break;
		}
	}
	return 0;
}