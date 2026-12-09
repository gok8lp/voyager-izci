#ifndef ARAYUZ_GUNLUK_H
#define ARAYUZ_GUNLUK_H

#include "durum.h"

/* Görev günlüğü: olaylar dikey listede (dar ekranda iki sütun). Seçim tarihi değiştirir.
   Sonraki y'yi döner. */
float gunluk_ciz(Durum *d, float x, float y, float genislik);

#endif
