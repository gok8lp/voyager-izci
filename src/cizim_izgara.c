#include "cizim_izgara.h"
#include "olcek.h"
#include <math.h>

#define HALKA_SAYISI 6
#define KESIK_SAYISI 14

static const double halka_au[HALKA_SAYISI] = {1, 5, 10, 50, 100, 150};

static float halka_yaricapi(double au, int logaritmik)
{
    return olcek_konum((Konum){au, 0.0, 0.0}, logaritmik).x;
}

void izgara_ciz(const Durum *d)
{
    float dis = 0.0f;
    for (int i = 0; i < HALKA_SAYISI; i++) {
        float r = halka_yaricapi(halka_au[i], d->logaritmik);
        float alfa = (halka_au[i] == 1 || halka_au[i] == 10 || halka_au[i] == 100) ? 0.34f : 0.2f;
        DrawCircle3D((Vector3){0, 0, 0}, r, (Vector3){1, 0, 0}, 90.0f, Fade(RENK_CIZGI, alfa));
        dis = r;
    }
    for (int a = 0; a < 360; a += 30) {
        float rad = (float)a * DEG2RAD;
        DrawLine3D((Vector3){0, 0, 0}, (Vector3){dis * cosf(rad), 0, dis * sinf(rad)},
                   Fade(RENK_CIZGI, 0.16f));
    }
}

/* Kesikli dikey çizgi: noktadan düzleme; ayak noktasında küçük halka. */
static void tek_dusum(Vector3 p, float halka, Color renk)
{
    Vector3 ayak = {p.x, 0.0f, p.z};
    if (fabsf(p.y) > halka * 0.5f) {
        for (int i = 0; i < KESIK_SAYISI; i += 2) {
            float t0 = (float)i / KESIK_SAYISI, t1 = (float)(i + 1) / KESIK_SAYISI;
            DrawLine3D((Vector3){p.x, p.y * t0, p.z}, (Vector3){p.x, p.y * t1, p.z}, renk);
        }
    }
    DrawCircle3D(ayak, halka, (Vector3){1, 0, 0}, 90.0f, renk);
}

void dusum_ciz(const Durum *d)
{
    float u = d->mesafe * 0.0055f;  /* ekranda sabit boyutlu küçük halka */
    for (int g = 0; g < GEZEGEN_SAYISI; g++)
        tek_dusum(d->gezegen_ekran[g], u * 0.7f, Fade(RENK_GRI, 0.28f));
    tek_dusum(d->voyager_ekran, u * 0.9f, Fade(RENK_ALTIN, 0.6f));
}
