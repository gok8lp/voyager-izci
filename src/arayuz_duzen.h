#ifndef ARAYUZ_DUZEN_H
#define ARAYUZ_DUZEN_H

#include "durum.h"

/* Ekran boyutuna göre panel ve sahne dikdörtgenlerini, ui ölçeğini hesaplar. */
void duzen_hesapla(Durum *d);
/* Kontrol satırı yüksekliği (mobilde en az 44 px). */
float duzen_dugme_yuksekligi(const Durum *d);

#endif
