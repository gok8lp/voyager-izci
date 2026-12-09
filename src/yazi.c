#include "yazi.h"
#include <stdio.h>
#include <string.h>

#define YAZI_BOYUTU 32

static Font yukle(const char *yol, int *kod, int sayi)
{
    Font f = LoadFontEx(yol, YAZI_BOYUTU, kod, sayi);
    if (f.texture.id == 0) return GetFontDefault();
    SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
    return f;
}

void yazi_yukle(Durum *d)
{
    char metin[256];
    int n = 0, sayi = 0;
    for (int c = 32; c < 127; c++) metin[n++] = (char)c;
    metin[n] = '\0';
    strcat(metin, "ğüşıöçĞÜŞİÖÇ°·–—’");
    int *kod = LoadCodepoints(metin, &sayi);
    d->yazi = yukle("assets/DejaVuSansMono.ttf", kod, sayi);
    d->kalin = yukle("assets/DejaVuSansMono-Bold.ttf", kod, sayi);
    UnloadCodepoints(kod);
}

void yazi_ciz(const Durum *d, const char *metin, Vector2 konum, float boyut, Color renk, int kalin)
{
    DrawTextEx(kalin ? d->kalin : d->yazi, metin, konum, boyut, 0.0f, renk);
}

float yazi_genislik(const Durum *d, const char *metin, float boyut, int kalin)
{
    return MeasureTextEx(kalin ? d->kalin : d->yazi, metin, boyut, 0.0f).x;
}

float yazi_paragraf(const Durum *d, const char *metin, float x, float y, float genislik,
                    float alt, float boyut, Color renk)
{
    char satir[256] = "", aday[512], kelime[128];
    const char *p = metin;
    float adim = boyut * 1.3f;
    while (*p) {
        int n = 0;
        while (*p == ' ') p++;
        while (*p && *p != ' ' && n < 127) kelime[n++] = *p++;
        kelime[n] = '\0';
        if (!n) break;
        snprintf(aday, sizeof aday, "%s%s%s", satir, satir[0] ? " " : "", kelime);
        if (satir[0] && yazi_genislik(d, aday, boyut, 0) > genislik) {
            if (y + adim <= alt) yazi_ciz(d, satir, (Vector2){x, y}, boyut, renk, 0);
            y += adim;
            snprintf(satir, sizeof satir, "%s", kelime);
        } else {
            snprintf(satir, sizeof satir, "%s", aday);
        }
    }
    if (satir[0] && y + adim <= alt) yazi_ciz(d, satir, (Vector2){x, y}, boyut, renk, 0);
    return y + adim;
}
