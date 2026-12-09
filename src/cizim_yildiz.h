#ifndef CIZIM_YILDIZ_H
#define CIZIM_YILDIZ_H

#include "durum.h"

void yildiz_hazirla(Durum *d);  /* sabit tohumlu, her açılışta aynı gökyüzü */
void yildiz_ciz(const Durum *d); /* BeginMode3D içinde; kamerayla birlikte kayar */

#endif
