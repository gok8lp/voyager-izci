#ifndef CIZIM_IZGARA_H
#define CIZIM_IZGARA_H

#include "durum.h"

/* Ekliptik düzleminde soluk kutupsal ızgara: AU halkaları ve 30° radyal çizgiler. */
void izgara_ciz(const Durum *d);
/* Gezegenlerden ve Voyager'dan ekliptik düzlemine kesikli düşüm çizgisi ve işaret halkası. */
void dusum_ciz(const Durum *d);

#endif
