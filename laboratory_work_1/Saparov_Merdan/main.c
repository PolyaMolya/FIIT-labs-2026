#include <stdio.h>

int main() {
    double h, w, d;
    double dsp, dvp, wood;

    printf("Vvedite vysotu (180-220), shirinu (80-120), glubinu (50-90):\n");
    scanf("%lf %lf %lf", &h, &w, &d);

    if (h < 180 || h > 220 || w < 80 || w > 120 || d < 50 || d > 90) {
        printf("Oshibka: razmery vne dopustimyh predelov\n");
        return 1;
    }

    printf("Vvedite plotnosti DSP, DVP, dereva:\n");
    scanf("%lf %lf %lf", &dsp, &dvp, &wood);

    double massa_stenki = h * w * 0.5 * dvp;
    double massa_bokovin = 2 * (h * d * 1.5 * dsp);
    double massa_kryshek = 2 * (w * d * 1.5 * dsp);
    double massa_dverey = h * w * 1.0 * wood;

    int chislo_polok = (int)(h / 40);
    double massa_polok = chislo_polok * (w * d * 1.5 * dsp);

    double total = massa_stenki + massa_bokovin + massa_kryshek
                 + massa_dverey + massa_polok;

    printf("Massa shkafa: %.2f kg\n", total / 1000.0);

    return 0;
}
