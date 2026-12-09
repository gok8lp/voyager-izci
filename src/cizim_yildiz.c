#include "cizim_yildiz.h"
#include <math.h>

#define YILDIZ_UZAKLIK 700.0f  /* kamera uzak düzlemi 1000 */
#define IKI_PI 6.2831853f

static unsigned rastgele(unsigned *tohum)
{
    *tohum = *tohum * 1664525u + 1013904223u;
    return *tohum >> 8;
}

static float birim(unsigned *tohum)  /* 0..1 */
{
    return (float)(rastgele(tohum) & 0xFFFF) / 65535.0f;
}

void yildiz_hazirla(Durum *d)
{
    unsigned tohum = 1977u;
    for (int i = 0; i < YILDIZ_SAYISI; i++) {
        float z = birim(&tohum) * 2.0f - 1.0f;
        float a = birim(&tohum) * IKI_PI;
        float r = sqrtf(1.0f - z * z);
        d->yildiz[i] = (Vector3){r * cosf(a) * YILDIZ_UZAKLIK, z * YILDIZ_UZAKLIK,
                                 r * sinf(a) * YILDIZ_UZAKLIK};
    }
}

void yildiz_ciz(const Durum *d)
{
    const Vector3 k = d->kamera.position;
    for (int i = 0; i < YILDIZ_SAYISI; i++) {
        unsigned char parlaklik = (unsigned char)(70 + (i % 3) * 25);
        Color renk = {parlaklik, parlaklik, (unsigned char)(parlaklik + 8), 255};
        Vector3 p = {k.x + d->yildiz[i].x, k.y + d->yildiz[i].y, k.z + d->yildiz[i].z};
        DrawCube(p, 1.1f, 1.1f, 1.1f, renk);
    }
}
