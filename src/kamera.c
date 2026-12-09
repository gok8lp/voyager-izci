#include "kamera.h"
#include "olcek.h"
#include "voyager.h"
#include <math.h>

#define MESAFE_ENAZ 0.3f
#define MESAFE_ENCOK 250.0f
#define PITCH_SINIR 1.4835f      /* 85° */
#define ATALET_SONUM 3.5f        /* 1/sn: sürükleme hızının sönüm katsayısı */
#define YAKLASMA_HIZI 9.0f       /* yakınlaştırma yumuşatma katsayısı */
#define HEDEF_HIZI 4.5f          /* hedef konuma geçiş katsayısı */

void kamera_takip_ayarla(Durum *d, int ac)
{
    d->takip = ac;
    d->hedef_mesafe = ac ? 4.0f : 60.0f;
}

/* Parmak/fare bırakılınca dönüş hızı üstel sönerek durur. */
static void atalet_isle(Durum *d, float dt)
{
    if (d->basili && d->surukle) return;
    d->yaw += d->yaw_hizi * dt;
    d->pitch += d->pitch_hizi * dt;
    float s = expf(-ATALET_SONUM * dt);
    d->yaw_hizi *= s;
    d->pitch_hizi *= s;
    if (fabsf(d->yaw_hizi) < 0.001f) d->yaw_hizi = 0.0f;
    if (fabsf(d->pitch_hizi) < 0.001f) d->pitch_hizi = 0.0f;
}

/* Mesafe log uzayında yaklaşır: yakında ve uzakta aynı yumuşaklık. */
static void mesafeyi_yaklastir(Durum *d, float dt)
{
    d->hedef_mesafe = fmaxf(MESAFE_ENAZ, fminf(MESAFE_ENCOK, d->hedef_mesafe));
    float k = 1.0f - expf(-YAKLASMA_HIZI * dt);
    d->mesafe *= powf(d->hedef_mesafe / d->mesafe, k);
}

static void hedefi_kaydir(Durum *d, float dt)
{
    Vector3 amac = {0.0f, 0.0f, 0.0f};  /* Güneş */
    if (d->takip) amac = olcek_konum(voyager_konumu(d->jd), d->logaritmik);
    float k = 1.0f - expf(-HEDEF_HIZI * dt);
    d->hedef.x += (amac.x - d->hedef.x) * k;
    d->hedef.y += (amac.y - d->hedef.y) * k;
    d->hedef.z += (amac.z - d->hedef.z) * k;
}

void kamera_guncelle(Durum *d, float dt)
{
    atalet_isle(d, dt);
    d->pitch = fmaxf(-PITCH_SINIR, fminf(PITCH_SINIR, d->pitch));
    if (d->mesafe <= 0.0f) d->mesafe = d->hedef_mesafe;
    mesafeyi_yaklastir(d, dt);
    hedefi_kaydir(d, dt);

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
