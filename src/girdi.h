#ifndef GIRDI_H
#define GIRDI_H

#include "durum.h"

/* İmleç/dokunma durumunu okur; panel dışında başlayan sürüklemeyle kamerayı döndürür,
   tekerlek ve iki parmak sıkıştırmayla yakınlaştırır. Panel yerleşimi önce hesaplanmış olmalı. */
void girdi_guncelle(Durum *d);

#endif
