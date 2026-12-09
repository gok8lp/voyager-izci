#include "arayuz_telemetri.h"
#include "voyager.h"
#include "yazi.h"
#include "zaman.h"
#include <math.h>
#include <stdio.h>

#define AU_KM 149597870.7
#define ISIK_SN_PER_AU 499.004784
#define ETIKET_BOYUT 12.0f
#define DEGER_SUTUNU 84.0f   /* geniş panelde rakamların başladığı yer */

typedef struct { char sayi[2][16]; const char *birim[2]; } Deger;

static double uzunluk(Konum k)
{
    return sqrt(k.x * k.x + k.y * k.y + k.z * k.z);
}

static Deger tek(double v, const char *birim)
{
    Deger r = {{"", ""}, {birim, ""}};
    snprintf(r.sayi[0], sizeof r.sayi[0], "%.2f", v);
    return r;
}

/* Büyük rakam, küçük birim; rakamlar mono olduğu için satırlar hizalı kalır. */
static void deger_ciz(const Durum *d, float x, float y, float rakam, const Deger *v)
{
    float kucuk = 12.0f * d->ui;
    for (int i = 0; i < 2 && v->sayi[i][0]; i++) {
        yazi_ciz(d, v->sayi[i], (Vector2){x, y}, rakam, RENK_METIN, 0);
        x += yazi_genislik(d, v->sayi[i], rakam, 0) + 3.0f;
        yazi_ciz(d, v->birim[i], (Vector2){x, y + rakam - kucuk - 1.0f}, kucuk, RENK_GRI, 0);
        x += yazi_genislik(d, v->birim[i], kucuk, 0) + 8.0f;
    }
}

static void baslik_ciz(const Durum *d, float x, float y, float gen)
{
    char tarih[32];
    float b = 17.0f * d->ui;
    tarih_metni(d->jd, tarih, sizeof tarih);
    yazi_ciz(d, "Voyager 1", (Vector2){x, y}, b, RENK_ALTIN, 1);
    yazi_ciz(d, tarih, (Vector2){x + gen - yazi_genislik(d, tarih, b - 2, 0), y + 1}, b - 2, RENK_GRI, 0);
}

float telemetri_ciz(const Durum *d, float x, float y, float gen)
{
    Konum v = voyager_konumu(d->jd), e = gezegen_konumu(DUNYA, d->jd);
    double dakika = uzunluk((Konum){v.x - e.x, v.y - e.y, v.z - e.z}) * ISIK_SN_PER_AU / 60.0;
    int dk = (int)(dakika + 0.5);
    Deger gunes = tek(uzunluk(v), "AU"), dunya = tek(uzunluk((Konum){v.x - e.x, v.y - e.y, v.z - e.z}), "AU");
    Deger isik = {{"", ""}, {"sa", "dk"}}, hiz = tek(uzunluk(voyager_hizi(d->jd)) * AU_KM / 86400.0, "km/s");
    snprintf(isik.sayi[0], sizeof isik.sayi[0], "%d", dk / 60);
    snprintf(isik.sayi[1], sizeof isik.sayi[1], "%02d", dk % 60);
    const char *etiket[4] = {"Güneş", "Dünya", "Işık", "Hız"};
    const Deger *deger[4] = {&gunes, &dunya, &isik, &hiz};

    baslik_ciz(d, x, y, gen);
    y += 32.0f;
    if (d->dar) {  /* 2x2: etiket üstte, rakam altta */
        float rakam = 20.0f, hucre = 44.0f;
        for (int i = 0; i < 4; i++) {
            float cx = x + (i % 2) * gen / 2, cy = y + (i / 2) * hucre;
            yazi_ciz(d, etiket[i], (Vector2){cx, cy}, ETIKET_BOYUT, RENK_GRI, 0);
            deger_ciz(d, cx, cy + 14.0f, rakam, deger[i]);
        }
        return y + 2 * 44.0f;
    }
    float rakam = 22.0f * d->ui, satir = 32.0f;
    for (int i = 0; i < 4; i++) {
        float cy = y + i * satir;
        yazi_ciz(d, etiket[i], (Vector2){x, cy + rakam - ETIKET_BOYUT - 1.0f}, ETIKET_BOYUT, RENK_GRI, 0);
        deger_ciz(d, x + DEGER_SUTUNU, cy, rakam, deger[i]);
    }
    return y + 4 * satir;
}
