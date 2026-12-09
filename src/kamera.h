#ifndef KAMERA_H
#define KAMERA_H

#include "durum.h"

/* yaw/pitch/mesafe değerlerinden Camera3D'yi günceller; takip modunda hedef Voyager'a kayar. */
void kamera_guncelle(Durum *d, float dt);
void kamera_takip_ayarla(Durum *d, int ac);

#endif
