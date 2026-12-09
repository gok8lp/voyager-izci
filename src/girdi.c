#include "girdi.h"
#include <math.h>

#define DONME_HASSASIYETI 0.006f

#ifdef PLATFORM_WEB
#include <emscripten/html5.h>

/* Aynı karede basılıp bırakılan tıklamayı raylib kaçırır; basma olayı burada kilitlenir. */
static volatile int kilit_var;
static volatile float kilit_x, kilit_y;

static EM_BOOL fare_basti(int tur, const EmscriptenMouseEvent *e, void *u)
{
    (void)tur; (void)u;
    kilit_x = (float)e->targetX;
    kilit_y = (float)e->targetY;
    kilit_var = 1;
    return EM_FALSE;
}

static EM_BOOL dokunma_basti(int tur, const EmscriptenTouchEvent *e, void *u)
{
    (void)tur; (void)u;
    if (e->numTouches > 0) {
        kilit_x = (float)e->touches[0].targetX;
        kilit_y = (float)e->touches[0].targetY;
        kilit_var = 1;
    }
    return EM_FALSE;
}

static void kilidi_kur(void)
{
    static int kuruldu;
    if (kuruldu) return;
    kuruldu = 1;
    emscripten_set_mousedown_callback("#canvas", 0, 0, fare_basti);
    emscripten_set_touchstart_callback("#canvas", 0, 0, dokunma_basti);
}

/* Kilitli basma varsa (raylib görmediyse de) bu karede "basıldı" sayılır. */
static int kilitli_basma(Vector2 *p)
{
    kilidi_kur();
    if (!kilit_var) return 0;
    kilit_var = 0;
    *p = (Vector2){kilit_x, kilit_y};
    return 1;
}
#else
static int kilitli_basma(Vector2 *p) { (void)p; return 0; }
#endif

static void imleci_oku(Durum *d, int dokunus)
{
    Vector2 p = dokunus > 0 ? GetTouchPosition(0) : GetMousePosition();
    int basili = dokunus > 0 || IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    int kilit = kilitli_basma(&p);
    d->basildi = (basili && !d->basili) || kilit;
    d->basili = basili || kilit;  /* kilit tek karelik basılı sayılır */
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
