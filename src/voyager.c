/* Voyager 1: Horizons tablosundan kübik Hermite ara değerleme. */
#include "voyager.h"
#include "gezegen.h"
#include "voyager_veri.h"
#include "zaman.h"

double voyager_jd_firlatma(void) { return jd_tarihten(1977, 9, 5, 12 + 56 / 60.0); }
double voyager_jd_tablo_sonu(void) { return voyager_kayitlari[voyager_kayit_sayisi - 1].jd; }

static Konum konum_oku(const VoyagerKayit *k) { Konum o = {k->x, k->y, k->z}; return o; }
static Konum hiz_oku(const VoyagerKayit *k) { Konum o = {k->vx, k->vy, k->vz}; return o; }

/* jd'yi çevreleyen kayıt çiftinin ilk indeksi (ikili arama) */
static int aralik_bul(double jd) {
    int alt = 0, ust = voyager_kayit_sayisi - 1;
    while (ust - alt > 1) {
        int orta = (alt + ust) / 2;
        if (voyager_kayitlari[orta].jd <= jd) alt = orta; else ust = orta;
    }
    return alt;
}

/* Hermite baz fonksiyonları; tür 0: konum, 1: hız (türev) */
static double hermite(double p0, double p1, double v0, double v1, double h, double s, int turev) {
    double s2 = s * s, s3 = s2 * s;
    if (!turev)
        return (2*s3 - 3*s2 + 1) * p0 + (s3 - 2*s2 + s) * h * v0 + (-2*s3 + 3*s2) * p1 + (s3 - s2) * h * v1;
    return ((6*s2 - 6*s) * p0 + (3*s2 - 4*s + 1) * h * v0 + (-6*s2 + 6*s) * p1 + (3*s2 - 2*s) * h * v1) / h;
}

static Konum ara_deger(double jd, int turev) {
    int i = aralik_bul(jd);
    const VoyagerKayit *a = &voyager_kayitlari[i], *b = a + 1;
    double h = b->jd - a->jd, s = (jd - a->jd) / h;
    Konum k;
    k.x = hermite(a->x, b->x, a->vx, b->vx, h, s, turev);
    k.y = hermite(a->y, b->y, a->vy, b->vy, h, s, turev);
    k.z = hermite(a->z, b->z, a->vz, b->vz, h, s, turev);
    return k;
}

/* Fırlatma ile ilk kayıt arası: Dünya konumundan ilk kayda doğrusal geçiş */
static Konum gecis(double jd, Konum dunya, Konum ilk) {
    double s = (jd - voyager_jd_firlatma()) / (voyager_kayitlari[0].jd - voyager_jd_firlatma());
    if (s < 0) s = 0;
    Konum k = {dunya.x + (ilk.x - dunya.x) * s, dunya.y + (ilk.y - dunya.y) * s, dunya.z + (ilk.z - dunya.z) * s};
    return k;
}

Konum voyager_konumu(double jd) {
    const VoyagerKayit *ilk = &voyager_kayitlari[0], *son = &voyager_kayitlari[voyager_kayit_sayisi - 1];
    if (jd < ilk->jd) return gecis(jd, gezegen_konumu(DUNYA, jd), konum_oku(ilk));
    if (jd > son->jd) {                                    /* son hızla doğrusal uzatma */
        double dt = jd - son->jd;
        Konum k = konum_oku(son);
        k.x += son->vx * dt; k.y += son->vy * dt; k.z += son->vz * dt;
        return k;
    }
    return ara_deger(jd, 0);
}

Konum voyager_hizi(double jd) {
    const VoyagerKayit *ilk = &voyager_kayitlari[0], *son = &voyager_kayitlari[voyager_kayit_sayisi - 1];
    if (jd < ilk->jd) {                                    /* Dünya hızı (merkezi fark), ilk kayıt hızına geçiş */
        Konum a = gezegen_konumu(DUNYA, jd - 0.5), b = gezegen_konumu(DUNYA, jd + 0.5);
        Konum v = {b.x - a.x, b.y - a.y, b.z - a.z};
        return gecis(jd, v, hiz_oku(ilk));
    }
    if (jd > son->jd) return hiz_oku(son);
    return ara_deger(jd, 1);
}
