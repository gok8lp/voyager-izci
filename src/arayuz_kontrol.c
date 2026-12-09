#include "arayuz_kontrol.h"
#include "arayuz_duzen.h"
#include "arayuz_metin.h"
#include "kamera.h"
#include "olaylar.h"
#include "yazi.h"
#include "zaman.h"
#include <stdio.h>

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
    DrawLineEx((Vector2){bas, yc}, (Vector2){tx, yc}, 2.0f, RENK_METIN);
    yil_etiketleri(d, r, bas, son);
    for (int i = 0; i < olay_sayisi(); i++) {
        float ox = zaman_x(d, olay(i)->jd, bas, son);
        int sec = d->secili_olay == i;
        DrawLineEx((Vector2){ox, yc - (sec ? 9 : 6)}, (Vector2){ox, yc + (sec ? 9 : 6)}, 2.0f,
                   sec ? RENK_ALTIN : RENK_GRI);
    }
    DrawCircleV((Vector2){tx, yc}, 5.0f, RENK_METIN);
}

static float hiz_satiri(Durum *d, float x, float y, float gen, float bh)
{
    static const char *adlar[4] = {"gerçek", "1 g/sn", "30 g/sn", "1 y/sn"};
    if (oynat_ikonu(d, (Rectangle){x - 6, y, 36, bh}, d->oynuyor)) d->oynuyor = !d->oynuyor;
    float sag, cx = x + 36;
    for (int i = 0; i < 4; i++) {
        if (secenek(d, cx, y, bh, adlar[i], d->hiz_sirasi == i, &sag)) {
            d->hiz_sirasi = i;
            d->oynuyor = 1;
        }
        cx = sag + 16;
    }
    float bugun = yazi_genislik(d, "Bugün", 13.0f * d->ui, 0);
    if (secenek(d, x + gen - bugun, y, bh, "Bugün", 0, NULL)) {
        d->jd = jd_simdi();
        d->hiz_sirasi = 0;
        d->oynuyor = 1;
        d->secili_olay = -1;
    }
    return y + bh;
}

/* "Ölçek  log · doğrusal": etiket gri, iki seçenek metin; tıklanan seçilir. */
static int anahtar(Durum *d, float x, float y, float bh, const char *ad, const char *a,
                   const char *b, int ilk_secili, float *sag)
{
    float s, ucret = 13.0f * d->ui, yer = ucret * 0.602f;
    yazi_ciz(d, ad, (Vector2){x, y + (bh - ucret) / 2}, ucret, RENK_GRI, 0);
    x += 7 * yer;
    int degisti = secenek(d, x, y, bh, a, ilk_secili, &s) && !ilk_secili;
    yazi_ciz(d, "·", (Vector2){s + 5, y + (bh - ucret) / 2}, ucret, RENK_CIZGI, 0);
    degisti |= secenek(d, s + 5 + 2 * yer, y, bh, b, !ilk_secili, sag) && ilk_secili;
    return degisti;
}

static float ayar_satirlari(Durum *d, float x, float y, float gen, float bh)
{
    float sag;
    if (anahtar(d, x, y, bh, "Ölçek", "log", "doğrusal", d->logaritmik, &sag)) d->logaritmik = !d->logaritmik;
    float tx = d->dar ? x + gen / 2 : x;
    if (!d->dar) y += bh;
    if (anahtar(d, tx, y, bh, "Takip", "açık", "kapalı", d->takip, &sag)) kamera_takip_ayarla(d, !d->takip);
    return y + bh;
}

float kontrol_ciz(Durum *d, float x, float y, float gen)
{
    float bh = duzen_dugme_yuksekligi(d);
    kaydirici(d, (Rectangle){x, y, gen, KAYDIRICI_YUKSEKLIK});
    y += KAYDIRICI_YUKSEKLIK;
    y = hiz_satiri(d, x, y, gen, bh);
    return ayar_satirlari(d, x, y, gen, bh);
}
