#ifndef ARAYUZ_TELEMETRI_H
#define ARAYUZ_TELEMETRI_H

#include "durum.h"

/* Başlık (ad + tarih) ve telemetri bloğunu çizer. Sonraki y'yi döner. */
float telemetri_ciz(const Durum *d, float x, float y, float genislik);

#endif
