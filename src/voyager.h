#ifndef VOYAGER_H
#define VOYAGER_H
#include "vektor.h"
Konum  voyager_konumu(double jd);   /* fırlatmadan önce Dünya konumu */
Konum  voyager_hizi(double jd);     /* AU/gün */
double voyager_jd_firlatma(void);   /* 1977-09-05 12:56 UT */
double voyager_jd_tablo_sonu(void); /* sonrası doğrusal uzatma */
#endif
