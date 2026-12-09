#include "arayuz_duzen.h"
#include "yazi.h"
#include <math.h>

#define DAR_ESIK 700
#define PANEL_GENISLIK 340.0f

void duzen_hesapla(Durum *d)
{
    float w = (float)GetScreenWidth(), h = (float)GetScreenHeight();
    d->dar = w < DAR_ESIK;
    d->ui = 1.0f;
    if (d->dar) {
        float ph = floorf(fminf(h * 0.5f, 430.0f));  /* sahne en az yarım ekran */
        d->panel = (Rectangle){0, h - ph, w, ph};
        d->sahne = (Rectangle){0, 0, w, h - ph};
    } else {
        d->panel = (Rectangle){0, 0, PANEL_GENISLIK, h};
        d->sahne = (Rectangle){PANEL_GENISLIK, 0, w - PANEL_GENISLIK, h};
    }
}

float duzen_dugme_yuksekligi(const Durum *d)
{
    return d->dar ? 44.0f : 32.0f;
}

int dugme(Durum *d, Rectangle alan, const char *etiket, int secili)
{
    int icinde = CheckCollisionPointRec(d->imlec, alan);
    Color zemin = secili ? (Color){58, 46, 22, 255} : (Color){18, 20, 26, 255};
    if (icinde && d->basili) zemin = (Color){38, 42, 52, 255};
    DrawRectangleRec(alan, zemin);
    DrawRectangleLinesEx(alan, 1.0f, secili ? RENK_ALTIN : RENK_CIZGI);

    float boyut = 16.0f * d->ui;
    float gen = yazi_genislik(d, etiket, boyut, 0);
    float izin = alan.width - 10.0f;
    if (gen > izin) {
        boyut *= izin / gen;
        gen = izin;
    }
    yazi_ciz(d, etiket, (Vector2){alan.x + (alan.width - gen) / 2, alan.y + (alan.height - boyut) / 2},
             boyut, secili ? RENK_ALTIN : RENK_METIN, 0);
    return d->basildi && icinde;
}
