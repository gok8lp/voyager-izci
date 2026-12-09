#ifndef ZAMAN_H
#define ZAMAN_H
double jd_tarihten(int yil, int ay, int gun, double saat); /* UT saat 0..24 */
void   tarih_jdden(double jd, int *yil, int *ay, int *gun);
void   tarih_metni(double jd, char *tampon, int boyut);    /* "1979-03-05" */
double jd_simdi(void);                                     /* time(NULL)'dan */
#endif
