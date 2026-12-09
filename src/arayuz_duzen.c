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
    return d->dar ? 44.0f : 28.0f;
}
