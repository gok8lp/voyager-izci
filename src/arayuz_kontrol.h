#ifndef ARAYUZ_KONTROL_H
#define ARAYUZ_KONTROL_H

#include "durum.h"

/* Zaman çizelgesi, hız, olay ve ayar düğmelerini çizer ve işler. Sonraki y'yi döner. */
float kontrol_ciz(Durum *d, float x, float y, float genislik);

#endif
