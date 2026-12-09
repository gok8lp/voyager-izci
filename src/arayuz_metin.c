#include "arayuz_metin.h"
#include "yazi.h"

#define SECENEK_BOYUT 13.0f
#define DOKUNMA_TASMA 6.0f

int tikla(const Durum *d, Rectangle alan)
{
    return d->basildi && CheckCollisionPointRec(d->imlec, alan);
}

int secenek(Durum *d, float x, float y, float yukseklik, const char *metin, int secili, float *sag)
{
    float b = SECENEK_BOYUT * d->ui, gen = yazi_genislik(d, metin, b, 0);
    float ust = y + (yukseklik - b) / 2;
    Color renk = secili ? RENK_METIN : RENK_GRI;
    yazi_ciz(d, metin, (Vector2){x, ust}, b, renk, 0);
    if (secili) DrawLineEx((Vector2){x, ust + b + 3}, (Vector2){x + gen, ust + b + 3}, 1.0f, renk);
    if (sag) *sag = x + gen;
    return tikla(d, (Rectangle){x - DOKUNMA_TASMA, y, gen + 2 * DOKUNMA_TASMA, yukseklik});
}

int oynat_ikonu(Durum *d, Rectangle alan, int oynuyor)
{
    float cx = alan.x + alan.width / 2, cy = alan.y + alan.height / 2, s = 7.0f;
    if (oynuyor) {
        DrawRectangleRec((Rectangle){cx - s + 1, cy - s, 4, 2 * s}, RENK_METIN);
        DrawRectangleRec((Rectangle){cx + 1, cy - s, 4, 2 * s}, RENK_METIN);
    } else {
        DrawTriangle((Vector2){cx - s + 2, cy - s}, (Vector2){cx - s + 2, cy + s},
                     (Vector2){cx + s + 2, cy}, RENK_METIN);
    }
    return tikla(d, alan);
}

void ayirac(float x, float y, float genislik)
{
    DrawLineEx((Vector2){x, y + 0.5f}, (Vector2){x + genislik, y + 0.5f}, 1.0f, RENK_CIZGI);
}
