#ifndef CIZIM_IZ_H
#define CIZIM_IZ_H

#include "durum.h"

/* Yörünge çizgilerini ve Voyager iz örneklerini bir kez önceden hesaplar. */
void iz_hazirla(Durum *d);
void yorunge_ciz(const Durum *d);
/* Fırlatmadan d->jd'ye kadar iz; son nokta olarak `simdiki` (ekran konumu) kullanılır. */
void iz_ciz(const Durum *d, Vector3 simdiki);

#endif
