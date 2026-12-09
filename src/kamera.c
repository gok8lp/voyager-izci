#include "kamera.h"
#include "olcek.h"
#include "voyager.h"
#include <math.h>

#define MESAFE_ENAZ 0.3f
#define MESAFE_ENCOK 250.0f

void kamera_takip_ayarla(Durum *d, int ac)
{
    d->takip = ac;
    d->mesafe = ac ? 4.0f : 60.0f;
}

void kamera_guncelle(Durum *d, float dt)
{
    d->pitch = fmaxf(-1.5f, fminf(1.5f, d->pitch));
    d->mesafe = fmaxf(MESAFE_ENAZ, fminf(MESAFE_ENCOK, d->mesafe));

    Vector3 amac = {0.0f, 0.0f, 0.0f};  /* Güneş */
    if (d->takip) amac = olcek_konum(voyager_konumu(d->jd), d->logaritmik);
    float k = fminf(1.0f, dt * 6.0f);
    d->hedef.x += (amac.x - d->hedef.x) * k;
    d->hedef.y += (amac.y - d->hedef.y) * k;
    d->hedef.z += (amac.z - d->hedef.z) * k;

    float yatay = d->mesafe * cosf(d->pitch);
    Camera3D *c = &d->kamera;
    c->target = d->hedef;
    c->position = (Vector3){d->hedef.x + yatay * sinf(d->yaw),
                            d->hedef.y + d->mesafe * sinf(d->pitch),
                            d->hedef.z + yatay * cosf(d->yaw)};
    c->up = (Vector3){0.0f, 1.0f, 0.0f};
    c->fovy = 45.0f;
    c->projection = CAMERA_PERSPECTIVE;
}
