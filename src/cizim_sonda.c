#include "cizim_sonda.h"
#include "raymath.h"
#include "rlgl.h"
#include <math.h>

#define RENK_CANAK ((Color){236, 233, 224, 255})
#define RENK_GOVDE ((Color){196, 152, 62, 255})
#define RENK_DIREK ((Color){150, 155, 164, 255})
#define RENK_RTG ((Color){120, 92, 40, 255})
#define RENK_KENAR ((Color){20, 18, 14, 150})

/* Eksen etrafında yönelen kısa silindir/koni: başlangıç ve bitiş noktalarıyla çizilir. */
static void parca(Vector3 a, Vector3 b, float ra, float rb, int kenar, Color renk, int cerceve)
{
    DrawCylinderEx(a, b, ra, rb, kenar, renk);
    if (cerceve) DrawCylinderWiresEx(a, b, ra, rb, kenar, RENK_KENAR);
}

/* Dünya yönü ve ona dik iki eksen (direk için yan, RTG için karşı yan). */
static void eksenleri_bul(const Durum *d, Vector3 *ileri, Vector3 *yan)
{
    Vector3 e = Vector3Subtract(d->gezegen_ekran[DUNYA], d->voyager_ekran);
    *ileri = Vector3Length(e) > 1e-6f ? Vector3Normalize(e) : (Vector3){1, 0, 0};
    *yan = Vector3Normalize(Vector3Perpendicular(*ileri));
}

static void model_ciz(Vector3 p, Vector3 ileri, Vector3 yan, float s)
{
    parca(Vector3Add(p, Vector3Scale(ileri, -0.25f * s)), Vector3Add(p, Vector3Scale(ileri, 0.2f * s)),
          0.65f * s, 0.65f * s, 6, RENK_GOVDE, 1);                       /* altıgen gövde */
    parca(Vector3Add(p, Vector3Scale(ileri, 0.2f * s)), Vector3Add(p, Vector3Scale(ileri, 0.85f * s)),
          0.12f * s, 1.7f * s, 20, RENK_CANAK, 1);                       /* yüksek kazançlı çanak */
    Vector3 direk = Vector3Add(p, Vector3Scale(yan, 5.5f * s));
    parca(p, direk, 0.035f * s, 0.035f * s, 4, RENK_DIREK, 0);           /* magnetometre direği */
    Vector3 rtg = Vector3Add(p, Vector3Scale(yan, -1.6f * s));
    parca(p, rtg, 0.05f * s, 0.05f * s, 4, RENK_DIREK, 0);               /* RTG kolu */
    parca(Vector3Add(rtg, Vector3Scale(ileri, -0.25f * s)), Vector3Add(rtg, Vector3Scale(ileri, 0.25f * s)),
          0.2f * s, 0.2f * s, 8, RENK_RTG, 0);
}

void sonda_ciz(const Durum *d)
{
    Vector3 p = d->voyager_ekran, ileri, yan;
    DrawSphereEx(p, d->mesafe * 0.0045f, 8, 8, RENK_ALTIN);  /* uzaktan okunan nokta */
    eksenleri_bul(d, &ileri, &yan);
    rlDisableBackfaceCulling();  /* çanağın iç yüzü de görünsün */
    model_ciz(p, ileri, yan, d->mesafe * 0.0065f * (1.0f + 2.5f * expf(-d->mesafe / 10.0f)));  /* yakınken büyür */
    rlEnableBackfaceCulling();
}
