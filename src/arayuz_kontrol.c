#include "arayuz_kontrol.h"
#include "arayuz_duzen.h"
#include "kamera.h"
#include "olaylar.h"
#include "yazi.h"
#include "zaman.h"
#include <stdio.h>

#define BOSLUK 4.0f

#define KAYDIRICI_YUKSEKLIK 44.0f
#define YIL_ILK 1980
#define YIL_SON 2030

static float zaman_x(const Durum *d, double jd, float bas, float son)
{
    return bas + (float)((jd - d->jd_bas) / (d->jd_son - d->jd_bas)) * (son - bas);
}

static void yil_etiketleri(const Durum *d, Rectangle r, float bas, float son)
{
    char metin[8];
    for (int y = YIL_ILK; y <= YIL_SON; y += 10) {
        snprintf(metin, sizeof metin, "%d", y);
        float gen = yazi_genislik(d, metin, 12.0f, 0);
        float x = zaman_x(d, jd_tarihten(y, 1, 1, 0.0), bas, son);
        DrawLineEx((Vector2){x, r.y + 20}, (Vector2){x, r.y + 24}, 1.0f, RENK_CIZGI);
        yazi_ciz(d, metin, (Vector2){x - gen / 2, r.y + 26}, 12.0f, RENK_GRI, 0);
    }
}

static void kaydirici(Durum *d, Rectangle r)
{
    float bas = r.x + 10.0f, son = r.x + r.width - 10.0f, yc = r.y + 12.0f;
    if (d->basildi && CheckCollisionPointRec(d->imlec, r)) d->kaydirici_aktif = 1;
    if (d->kaydirici_aktif) {
        float u = (d->imlec.x - bas) / (son - bas);
        u = u < 0.0f ? 0.0f : (u > 1.0f ? 1.0f : u);
        d->jd = d->jd_bas + u * (d->jd_son - d->jd_bas);
        d->secili_olay = -1;
    }
    float tx = zaman_x(d, d->jd, bas, son);
    DrawLineEx((Vector2){bas, yc}, (Vector2){son, yc}, 2.0f, RENK_CIZGI);
    DrawLineEx((Vector2){bas, yc}, (Vector2){tx, yc}, 2.0f, RENK_ALTIN);
    yil_etiketleri(d, r, bas, son);
    for (int i = 0; i < olay_sayisi(); i++) {
        float ox = zaman_x(d, olay(i)->jd, bas, son);
        int sec = d->secili_olay == i;
        DrawLineEx((Vector2){ox, yc - (sec ? 9 : 6)}, (Vector2){ox, yc + (sec ? 9 : 6)}, 2.0f,
                   sec ? RENK_ALTIN : (Color){190, 194, 202, 255});
    }
    DrawCircleV((Vector2){tx, yc}, 8.0f, RENK_ALTIN);
}

static float hiz_satiri(Durum *d, float x, float y, float gen, float bh)
{
    static const char *adlar[4] = {"gerçek", "1 g/sn", "30 g/sn", "1 y/sn"};
    float w = (gen - 4 * BOSLUK) / 5.0f;
    Rectangle r = {x, y, w, bh};
    if (dugme(d, r, d->oynuyor ? "Dur" : "Oynat", 0)) d->oynuyor = !d->oynuyor;
    for (int i = 0; i < 4; i++) {
        r.x = x + (i + 1) * (w + BOSLUK);
        if (dugme(d, r, adlar[i], d->hiz_sirasi == i)) {
            d->hiz_sirasi = i;
            d->oynuyor = 1;
        }
    }
    return y + bh + BOSLUK;
}

static float olay_satirlari(Durum *d, float x, float y, float gen, float bh)
{
    float w = (gen - BOSLUK) / 2.0f;
    int n = olay_sayisi();
    for (int i = 0; i < n; i++) {
        Rectangle r = {x + (i % 2) * (w + BOSLUK), y + (i / 2) * (bh + BOSLUK), w, bh};
        if (dugme(d, r, olay(i)->ad, d->secili_olay == i)) {
            d->jd = olay(i)->jd;
            d->secili_olay = i;
            d->oynuyor = 0;
        }
    }
    return y + ((n + 1) / 2) * (bh + BOSLUK);
}

static float ayar_satiri(Durum *d, float x, float y, float gen, float bh)
{
    float kalan = gen - 2 * BOSLUK;
    Rectangle r = {x, y, kalan * 0.24f, bh};
    if (dugme(d, r, "Bugün", 0)) {
        d->jd = jd_simdi();
        d->hiz_sirasi = 0;
        d->oynuyor = 1;
        d->secili_olay = -1;
    }
    r.x += r.width + BOSLUK;
    r.width = kalan * 0.38f;
    if (dugme(d, r, d->logaritmik ? "Ölçek: log" : "Ölçek: doğrusal", 0)) d->logaritmik = !d->logaritmik;
    r.x += r.width + BOSLUK;
    r.width = kalan * 0.38f;
    if (dugme(d, r, "Voyager'ı takip", d->takip)) kamera_takip_ayarla(d, !d->takip);
    return y + bh + BOSLUK;
}

float kontrol_ciz(Durum *d, float x, float y, float gen)
{
    float bh = duzen_dugme_yuksekligi(d);
    kaydirici(d, (Rectangle){x, y, gen, KAYDIRICI_YUKSEKLIK});
    y += KAYDIRICI_YUKSEKLIK + BOSLUK;
    y = hiz_satiri(d, x, y, gen, bh);
    y = olay_satirlari(d, x, y, gen, bh);
    return ayar_satiri(d, x, y, gen, bh);
}
