#ifndef GEZEGEN_H
#define GEZEGEN_H
#include "vektor.h"
enum { MERKUR, VENUS, DUNYA, MARS, JUPITER, SATURN, URANUS, NEPTUN, GEZEGEN_SAYISI };
typedef struct {
    const char *ad;
    unsigned char r, g, b;
    double yaricap_km;
    double donem_gun;
} GezegenBilgi;
const GezegenBilgi *gezegen_bilgi(int gezegen);
Konum gezegen_konumu(int gezegen, double jd);
#endif
