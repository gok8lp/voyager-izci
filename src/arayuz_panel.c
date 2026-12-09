#include "arayuz_panel.h"
#include "arayuz_gunluk.h"
#include "arayuz_kontrol.h"
#include "arayuz_metin.h"
#include "arayuz_telemetri.h"
#include "olaylar.h"
#include "yazi.h"

#define KENAR 16.0f
#define BOSLUK 8.0f

static void aciklama_ciz(const Durum *d, float x, float y, float gen, float alt)
{
    float b = (d->dar ? 13.0f : 14.0f) * d->ui;
    if (d->secili_olay < 0) {
        yazi_paragraf(d, "Bir olay seçin ya da çizelgeyi kaydırın.", x, y, gen, alt, b, RENK_GRI);
        return;
    }
    yazi_paragraf(d, olay(d->secili_olay)->aciklama, x, y, gen, alt, b, RENK_METIN);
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

    float x = p.x + KENAR, gen = p.width - 2 * KENAR;
    float y = telemetri_ciz(d, x, p.y + (d->dar ? BOSLUK : KENAR), gen) + BOSLUK;
    ayirac(x, y, gen);
    y = kontrol_ciz(d, x, y + BOSLUK / 2, gen) + BOSLUK / 2;
    ayirac(x, y, gen);
    y = gunluk_ciz(d, x, y + BOSLUK / 2, gen) + BOSLUK / 2;
    ayirac(x, y, gen);
    aciklama_ciz(d, x, y + BOSLUK, gen, p.y + p.height - BOSLUK);
}
