#include "arayuz_gunluk.h"
#include "arayuz_metin.h"
#include "olaylar.h"
#include "yazi.h"
#include "zaman.h"

#define SATIR_GENIS 28.0f
#define SATIR_DAR 44.0f
#define TARIH_SUTUNU 92.0f

static void sec(Durum *d, int i)
{
    d->jd = olay(i)->jd;
    d->secili_olay = i;
    d->oynuyor = 0;
}

static void satir_ciz(Durum *d, Rectangle r, int i)
{
    char tarih[32];
    int secili = d->secili_olay == i;
    float b = 13.0f * d->ui;
    tarih_metni(olay(i)->jd, tarih, sizeof tarih);
    if (secili) DrawRectangleRec((Rectangle){r.x, r.y + 2, 2, r.height - 4}, RENK_ALTIN);
    if (d->dar) {  /* yıl küçük, ad altında; iki satır 44 px'e sığar */
        tarih[4] = '\0';
        yazi_ciz(d, tarih, (Vector2){r.x + 10, r.y + 6}, 11.0f, RENK_GRI, 0);
        yazi_ciz(d, olay(i)->ad, (Vector2){r.x + 10, r.y + 21}, b, RENK_METIN, secili);
    } else {
        float y = r.y + (r.height - b) / 2;
        yazi_ciz(d, tarih, (Vector2){r.x + 10, y}, b, RENK_GRI, 0);
        yazi_ciz(d, olay(i)->ad, (Vector2){r.x + 10 + TARIH_SUTUNU, y}, b, RENK_METIN, secili);
    }
    if (tikla(d, r)) sec(d, i);
}

float gunluk_ciz(Durum *d, float x, float y, float gen)
{
    int n = olay_sayisi();
    if (d->dar) {
        int satir = (n + 1) / 2;
        float w = gen / 2;
        for (int i = 0; i < n; i++)
            satir_ciz(d, (Rectangle){x + (i / satir) * w, y + (i % satir) * SATIR_DAR, w, SATIR_DAR}, i);
        return y + satir * SATIR_DAR;
    }
    for (int i = 0; i < n; i++)
        satir_ciz(d, (Rectangle){x, y + i * SATIR_GENIS, gen, SATIR_GENIS}, i);
    return y + n * SATIR_GENIS;
}
