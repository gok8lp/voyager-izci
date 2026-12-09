#include "arayuz_panel.h"
#include "arayuz_kontrol.h"
#include "olaylar.h"
#include "voyager.h"
#include "yazi.h"
#include "zaman.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define AU_KM 149597870.7
#define ISIK_SN_PER_AU 499.004784
#define BOSLUK_PANEL 12.0f
#define BOSLUK_UST 8.0f

static double uzunluk(Konum k)
{
    return sqrt(k.x * k.x + k.y * k.y + k.z * k.z);
}

static float bilgi_satiri(const Durum *d, float x, float y, const char *etiket, const char *deger)
{
    float b = 16.0f * d->ui;
    yazi_ciz(d, etiket, (Vector2){x, y}, b, RENK_GRI, 0);
    yazi_ciz(d, deger, (Vector2){x + yazi_genislik(d, "Dünya  ", b, 0), y}, b, RENK_METIN, 0);
    return y + b * 1.4f;
}

static void bilgi_satiri_k(const Durum *d, float x, float y, float s, const char *etiket,
                           const char *deger)
{
    yazi_ciz(d, etiket, (Vector2){x, y}, s, RENK_GRI, 0);
    yazi_ciz(d, deger, (Vector2){x + yazi_genislik(d, "Dünya ", s, 0), y}, s, RENK_METIN, 0);
}

typedef struct { char gunes[32], dunya[32], isik[32], hiz[32]; } Bilgi;

static Bilgi bilgi_hesapla(const Durum *d)
{
    Konum v = voyager_konumu(d->jd), e = gezegen_konumu(DUNYA, d->jd);
    double gunes = uzunluk(v);
    double dunya = uzunluk((Konum){v.x - e.x, v.y - e.y, v.z - e.z});
    int dakika = (int)(dunya * ISIK_SN_PER_AU / 60.0 + 0.5);
    Bilgi b;
    snprintf(b.gunes, sizeof b.gunes, "%.2f AU", gunes);
    snprintf(b.dunya, sizeof b.dunya, "%.2f AU", dunya);
    snprintf(b.isik, sizeof b.isik, "%d sa %02d dk", dakika / 60, dakika % 60);
    snprintf(b.hiz, sizeof b.hiz, "%.2f km/s", uzunluk(voyager_hizi(d->jd)) * AU_KM / 86400.0);
    return b;
}

/* Dar ekranda bilgi 2x2 ızgara; geniş panelde alt alta, mesafe milyar km'li. */
static float bilgi_ciz(const Durum *d, float x, float y, float gen)
{
    float b = 16.0f * d->ui;
    char tarih[32], deger[96];
    tarih_metni(d->jd, tarih, sizeof tarih);
    yazi_ciz(d, "Voyager 1", (Vector2){x, y}, b * 1.2f, RENK_ALTIN, 1);
    yazi_ciz(d, tarih, (Vector2){x + gen - yazi_genislik(d, tarih, b * 1.2f, 1), y}, b * 1.2f,
             RENK_METIN, 1);
    Bilgi i = bilgi_hesapla(d);
    if (d->dar) {
        y += b * 1.45f;
        float s = 14.0f, h2 = gen / 2;
        bilgi_satiri_k(d, x, y, s, "Güneş", i.gunes);
        bilgi_satiri_k(d, x + h2, y, s, "Dünya", i.dunya);
        bilgi_satiri_k(d, x, y + s * 1.4f, s, "Işık", i.isik);
        bilgi_satiri_k(d, x + h2, y + s * 1.4f, s, "Hız", i.hiz);
        return y + s * 2.8f;
    }
    y += b * 1.8f;
    snprintf(deger, sizeof deger, "%s · %.2f mlr km", i.gunes, atof(i.gunes) * AU_KM / 1e9);
    y = bilgi_satiri(d, x, y, "Güneş", deger);
    snprintf(deger, sizeof deger, "%s · %.2f mlr km", i.dunya, atof(i.dunya) * AU_KM / 1e9);
    y = bilgi_satiri(d, x, y, "Dünya", deger);
    y = bilgi_satiri(d, x, y, "Işık", i.isik);
    return bilgi_satiri(d, x, y, "Hız", i.hiz);
}

static void aciklama_ciz(const Durum *d, float x, float y, float gen, float alt)
{
    float b = (d->dar ? 14.0f : 15.0f) * d->ui;
    if (d->secili_olay < 0) {
        yazi_paragraf(d, "Bir olay seçin ya da çizelgeyi kaydırın.", x, y, gen, alt, b, RENK_GRI);
        return;
    }
    const Olay *o = olay(d->secili_olay);
    if (d->dar) {  /* ad zaten seçili düğmede yazıyor; yer kazanmak için yalnız açıklama */
        yazi_paragraf(d, o->aciklama, x, y, gen, alt, b, RENK_METIN);
        return;
    }
    if (y + b * 1.3f <= alt) yazi_ciz(d, o->ad, (Vector2){x, y}, b, RENK_ALTIN, 1);
    yazi_paragraf(d, o->aciklama, x, y + b * 1.4f, gen, alt, b, RENK_METIN);
}

void panel_ciz(Durum *d)
{
    Rectangle p = d->panel;
    DrawRectangleRec(p, (Color){10, 11, 15, 245});
    if (d->dar)
        DrawLineEx((Vector2){p.x, p.y}, (Vector2){p.x + p.width, p.y}, 1.0f, RENK_CIZGI);
    else
        DrawLineEx((Vector2){p.x + p.width, p.y}, (Vector2){p.x + p.width, p.y + p.height}, 1.0f,
                   RENK_CIZGI);

    float x = p.x + BOSLUK_PANEL, gen = p.width - 2 * BOSLUK_PANEL;
    float y = bilgi_ciz(d, x, p.y + (d->dar ? BOSLUK_UST : BOSLUK_PANEL), gen) + 6.0f;
    y = kontrol_ciz(d, x, y, gen) + 2.0f;
    aciklama_ciz(d, x, y, gen, p.y + p.height - BOSLUK_PANEL);
}
