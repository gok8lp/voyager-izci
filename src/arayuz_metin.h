#ifndef ARAYUZ_METIN_H
#define ARAYUZ_METIN_H

#include "durum.h"

/* Bu karede basıldıysa ve imleç alanın içindeyse 1. */
int tikla(const Durum *d, Rectangle alan);
/* Çerçevesiz metin seçeneği: seçiliyse kırık beyaz + alt çizgi, değilse gri.
   Satır [y, y+yukseklik] içinde dikey ortalanır; dokunma alanı 6 px yanlara taşar.
   `sag` verilirse çizilen metnin sağ kenarı yazılır. Basıldıysa 1 döner. */
int secenek(Durum *d, float x, float y, float yukseklik, const char *metin, int secili, float *sag);
/* Oynat (üçgen) / duraklat (iki çubuk) ikonu; alan dokunma alanıdır. Basıldıysa 1. */
int oynat_ikonu(Durum *d, Rectangle alan, int oynuyor);
/* Tek ince yatay ayraç. */
void ayirac(float x, float y, float genislik);

#endif
