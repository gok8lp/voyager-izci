#include "zaman.h"
#include <math.h>
#include <stdio.h>
#include <time.h>

/* Gregoryen takvim <-> Julian Day (Meeus algoritması) */
double jd_tarihten(int yil, int ay, int gun, double saat) {
    if (ay <= 2) { yil--; ay += 12; }
    int a = yil / 100, b = 2 - a + a / 4;
    return floor(365.25 * (yil + 4716)) + floor(30.6001 * (ay + 1)) + gun + b - 1524.5 + saat / 24.0;
}

void tarih_jdden(double jd, int *yil, int *ay, int *gun) {
    double j = jd + 0.5;
    long z = (long)floor(j);
    long a = z;
    if (z >= 2299161) {
        long alfa = (long)floor((z - 1867216.25) / 36524.25);
        a = z + 1 + alfa - alfa / 4;
    }
    long b = a + 1524, c = (long)floor((b - 122.1) / 365.25);
    long d = (long)floor(365.25 * c), e = (long)floor((b - d) / 30.6001);
    *gun = (int)(b - d - (long)floor(30.6001 * e));
    *ay = (int)(e < 14 ? e - 1 : e - 13);
    *yil = (int)(*ay > 2 ? c - 4716 : c - 4715);
}

void tarih_metni(double jd, char *tampon, int boyut) {
    int y, a, g;
    tarih_jdden(jd, &y, &a, &g);
    snprintf(tampon, boyut, "%04d-%02d-%02d", y, a, g);
}

double jd_simdi(void) { return 2440587.5 + (double)time(NULL) / 86400.0; }
