#include "arayuz_panel.h"
#include "arayuz_kontrol.h"
#include "olaylar.h"
#include "voyager.h"
#include "yazi.h"
#include "zaman.h"
#include <math.h>
#include <stdio.h>

#define AU_KM 149597870.7
#define ISIK_SN_PER_AU 499.004784
#define BOSLUK_PANEL 12.0f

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

static float bilgi_ciz(const Durum *d, float x, float y, float gen)
{
    float b = 16.0f * d->ui;
    char tarih[32], deger[96];
    tarih_metni(d->jd, tarih, sizeof tarih);
    yazi_ciz(d, "Voyager 1", (Vector2){x, y}, b * 1.2f, RENK_ALTIN, 1);
    yazi_ciz(d, tarih, (Vector2){x + gen - yazi_genislik(d, tarih, b * 1.2f, 1), y}, b * 1.2f,
             RENK_METIN, 1);
    y += b * 1.8f;

    Konum v = voyager_konumu(d->jd), e = gezegen_konumu(DUNYA, d->jd);
    double gunes = uzunluk(v);
    double dunya = uzunluk((Konum){v.x - e.x, v.y - e.y, v.z - e.z});
    int dakika = (int)(dunya * ISIK_SN_PER_AU / 60.0 + 0.5);
    double hiz = uzunluk(voyager_hizi(d->jd)) * AU_KM / 86400.0;

    snprintf(deger, sizeof deger, "%.2f AU · %.2f mlr km", gunes, gunes * AU_KM / 1e9);
    y = bilgi_satiri(d, x, y, "Güneş", deger);
    snprintf(deger, sizeof deger, "%.2f AU · %.2f mlr km", dunya, dunya * AU_KM / 1e9);
    y = bilgi_satiri(d, x, y, "Dünya", deger);
    snprintf(deger, sizeof deger, "%d sa %02d dk", dakika / 60, dakika % 60);
    y = bilgi_satiri(d, x, y, "Işık", deger);
    snprintf(deger, sizeof deger, "%.2f km/s", hiz);
    return bilgi_satiri(d, x, y, "Hız", deger);
}

static void aciklama_ciz(const Durum *d, float x, float y, float gen, float alt)
{
    float b = 15.0f * d->ui;
    if (d->secili_olay < 0) {
        yazi_paragraf(d, "Bir olay seçin ya da çizelgeyi kaydırın.", x, y, gen, alt, b, RENK_GRI);
        return;
    }
    const Olay *o = olay(d->secili_olay);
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
    float y = bilgi_ciz(d, x, p.y + BOSLUK_PANEL, gen) + 8.0f;
    y = kontrol_ciz(d, x, y, gen) + 6.0f;
    aciklama_ciz(d, x, y, gen, p.y + p.height - BOSLUK_PANEL);
}
