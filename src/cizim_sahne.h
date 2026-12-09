#ifndef CIZIM_SAHNE_H
#define CIZIM_SAHNE_H

#include "durum.h"

void sahne_hazirla(Durum *d);       /* yıldız, yörünge ve iz önhesapları */
void sahne_ciz_hedefe(Durum *d);    /* 3B sahneyi RenderTexture'a çizer; BeginDrawing'den ÖNCE çağır */
void sahne_goster(Durum *d);        /* BeginDrawing içinde: dokuyu ve etiketleri ekrana koyar */

#endif
