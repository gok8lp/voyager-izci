#include "girdi.h"
#include <math.h>

#define DONME_HASSASIYETI 0.006f

static void imleci_oku(Durum *d, int dokunus)
{
    Vector2 p = dokunus > 0 ? GetTouchPosition(0) : GetMousePosition();
    int basili = dokunus > 0 || IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    d->basildi = basili && !d->basili;
    d->basili = basili;
    d->onceki_imlec = d->imlec;
    d->imlec = p;
    if (d->basildi) d->surukle = !CheckCollisionPointRec(p, d->panel);
    if (!basili) {
        d->surukle = 0;
        d->kaydirici_aktif = 0;
    }
}

/* İki parmak: uzaklık oranı kadar yakınlaş. Sıkıştırma etkinse true döner. */
static int sikistirma_isle(Durum *d, int dokunus)
{
    if (dokunus < 2) {
        int bitti = d->sikistirma > 0.0f;
        d->sikistirma = 0.0f;
        if (bitti) d->onceki_imlec = d->imlec;  /* kalan parmak zıplatmasın */
        return bitti;
    }
    Vector2 a = GetTouchPosition(0), b = GetTouchPosition(1);
    float s = hypotf(a.x - b.x, a.y - b.y);
    if (d->sikistirma > 0.0f && s > 1.0f) d->hedef_mesafe *= d->sikistirma / s;
    d->sikistirma = s;
    return 1;
}

void girdi_guncelle(Durum *d)
{
    int dokunus = GetTouchPointCount();
    imleci_oku(d, dokunus);

    if (IsKeyPressed(KEY_SPACE)) d->oynuyor = !d->oynuyor;

    float tekerlek = GetMouseWheelMove();
    if (tekerlek != 0.0f && !CheckCollisionPointRec(d->imlec, d->panel))
        d->hedef_mesafe *= powf(0.9f, tekerlek);

    if (sikistirma_isle(d, dokunus)) return;
    if (d->basili && d->surukle && !d->kaydirici_aktif) {
        float dy = -(d->imlec.x - d->onceki_imlec.x) * DONME_HASSASIYETI;
        float dp = (d->imlec.y - d->onceki_imlec.y) * DONME_HASSASIYETI;
        d->yaw += dy;
        d->pitch += dp;
        float dt = fmaxf(GetFrameTime(), 0.004f);
        d->yaw_hizi = dy / dt;  /* bırakınca kamera bu hızla süzülür */
        d->pitch_hizi = dp / dt;
    }
}
