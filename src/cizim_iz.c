#include "cizim_iz.h"
#include "olcek.h"
#include "voyager.h"
#include "zaman.h"

#define ADIM_YAKIN 2.0     /* gün, fırlatmadan sonraki ilk 5 yıl */
#define ADIM_UZAK 10.0     /* gün */
#define YAKIN_SURE (5.0 * 365.25)

static void yorungeleri_hazirla(Durum *d)
{
    double jd0 = jd_tarihten(2000, 1, 1, 12.0);
    for (int g = 0; g < GEZEGEN_SAYISI; g++) {
        double donem = gezegen_bilgi(g)->donem_gun;
        for (int k = 0; k < YORUNGE_NOKTA; k++)
            d->yorunge[g][k] = gezegen_konumu(g, jd0 + donem * k / YORUNGE_NOKTA);
    }
}

void iz_hazirla(Durum *d)
{
    double bas = voyager_jd_firlatma();
    double t = bas;
    d->iz_sayisi = 0;
    while (t <= d->jd_son && d->iz_sayisi < IZ_MAX) {
        d->iz_jd[d->iz_sayisi] = t;
        d->iz[d->iz_sayisi++] = voyager_konumu(t);
        t += (t - bas < YAKIN_SURE) ? ADIM_YAKIN : ADIM_UZAK;
    }
    yorungeleri_hazirla(d);
}

void yorunge_ciz(const Durum *d)
{
    for (int g = 0; g < GEZEGEN_SAYISI; g++) {
        const GezegenBilgi *b = gezegen_bilgi(g);
        Color renk = Fade((Color){b->r, b->g, b->b, 255}, g == DUNYA ? 0.7f : 0.35f);
        Vector3 onceki = olcek_konum(d->yorunge[g][YORUNGE_NOKTA - 1], d->logaritmik);
        for (int k = 0; k < YORUNGE_NOKTA; k++) {
            Vector3 p = olcek_konum(d->yorunge[g][k], d->logaritmik);
            DrawLine3D(onceki, p, renk);
            onceki = p;
        }
    }
}

void iz_ciz(const Durum *d, Vector3 simdiki)
{
    if (d->iz_sayisi < 2) return;
    Color renk = Fade(RENK_ALTIN, 0.85f);
    Vector3 onceki = olcek_konum(d->iz[0], d->logaritmik);
    for (int i = 1; i < d->iz_sayisi && d->iz_jd[i] <= d->jd; i++) {
        Vector3 p = olcek_konum(d->iz[i], d->logaritmik);
        DrawLine3D(onceki, p, renk);
        onceki = p;
    }
    DrawLine3D(onceki, simdiki, renk);
}
