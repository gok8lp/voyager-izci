#ifndef YAZI_H
#define YAZI_H

#include "durum.h"

void yazi_yukle(Durum *d);
void yazi_ciz(const Durum *d, const char *metin, Vector2 konum, float boyut, Color renk, int kalin);
float yazi_genislik(const Durum *d, const char *metin, float boyut, int kalin);
/* Kelime sararak çizer; `alt` sınırını aşan satırlar çizilmez. Sonraki y'yi döner. */
float yazi_paragraf(const Durum *d, const char *metin, float x, float y, float genislik,
                    float alt, float boyut, Color renk);

#endif
