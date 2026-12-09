#ifndef ARAYUZ_DUZEN_H
#define ARAYUZ_DUZEN_H

#include "durum.h"

/* Ekran boyutuna göre panel ve sahne dikdörtgenlerini, ui ölçeğini hesaplar. */
void duzen_hesapla(Durum *d);
/* Düğmeyi çizer; bu karede basıldıysa 1 döner. Etiket sığmazsa küçülür. */
int dugme(Durum *d, Rectangle alan, const char *etiket, int secili);
/* Dokunma için düğme yüksekliği (mobilde en az 44 px). */
float duzen_dugme_yuksekligi(const Durum *d);

#endif
