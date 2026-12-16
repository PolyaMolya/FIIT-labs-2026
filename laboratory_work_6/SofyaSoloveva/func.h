#ifndef FUNC_H // всё, что между 1 и 30, защищено от повторного включения
#define FUNC_H
struct calc_result {
    double approx; //приближённое значение (то, что мы посчитали через ряд Тейлора)
    double exact; //эталонное значение (из встроенной sin, cos, exp, log);
    int terms; //сколько слагаемых реально успели сложить
};

struct calc_result sinn(double x, double eps, int max_terms); 
struct calc_result coss(double x, double eps, int max_terms); 
struct calc_result expp(double x, double eps, int max_terms); 
struct calc_result ln1pxx(double x, double eps, int max_terms);
//double eps - точность (напр 0.000001)
//int max_terms — макс число слагаемых (до 1000).

int read_mode(void);
int read_func(void);
double read_x(void);
double read_eps(void);
int read_terms(void);
int read_nmax(void);

#endif  
