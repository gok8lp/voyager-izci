#include "arayuz_duzen.h"
#include "arayuz_panel.h"
#include "cizim_cisim.h"
#include "cizim_sahne.h"
#include "durum.h"
#include "girdi.h"
#include "kamera.h"
#include "yazi.h"
#include "zaman.h"

#ifdef PLATFORM_WEB
#include <emscripten/emscripten.h>
#include <emscripten/html5.h>
#endif

static Durum durum;

static void baslat(Durum *d)
{
    d->jd_bas = jd_tarihten(1977, 9, 5, 0.0);
    d->jd_son = jd_tarihten(2035, 1, 1, 0.0);
    d->jd = jd_simdi();
    d->oynuyor = 1;  /* açılışta bugün, gerçek zamanlı akış */
    d->hiz_sirasi = 0;
    d->secili_olay = -1;
    d->logaritmik = 1;
    d->yaw = 0.6f;
    d->pitch = 0.436f;  /* ~25° yukarıdan */
    d->mesafe = d->hedef_mesafe = 60.0f;
    yazi_yukle(d);
    cisim_baslat();
    sahne_hazirla(d);
}

static void zamani_ilerlet(Durum *d, float dt)
{
    if (d->oynuyor && !d->kaydirici_aktif) d->jd += (double)dt * durum_hizi(d);
    if (d->jd >= d->jd_son) {
        d->jd = d->jd_son;
        d->oynuyor = 0;
    }
    if (d->jd < d->jd_bas) d->jd = d->jd_bas;
}

/* Web'de canvas'ın çizim boyutunu (backing store) kaplayıcının CSS boyutuna eşitler. raylib kendi
   ekran değişkenini günceller ama canvas.width/height'ı değil; bu yüzden gerçek canvas denetlenir. */
static void tarayici_boyutunu_izle(void)
{
#ifdef PLATFORM_WEB
    double w = 0.0, h = 0.0;
    int cw = 0, ch = 0;
    emscripten_get_element_css_size("#kap", &w, &h);
    emscripten_get_canvas_element_size("#canvas", &cw, &ch);
    if (w >= 1.0 && h >= 1.0 && ((int)w != cw || (int)h != ch)) {
        emscripten_set_canvas_element_size("#canvas", (int)w, (int)h);
        SetWindowSize((int)w, (int)h);
    }
#endif
}

static void kare(void)
{
    float dt = GetFrameTime();
    if (dt > 0.1f) dt = 0.1f;
    tarayici_boyutunu_izle();
    duzen_hesapla(&durum);
    girdi_guncelle(&durum);
    zamani_ilerlet(&durum, dt);
    kamera_guncelle(&durum, dt);
    sahne_ciz_hedefe(&durum);

    BeginDrawing();
    ClearBackground(RENK_ZEMIN);
    sahne_goster(&durum);
    panel_ciz(&durum);
    EndDrawing();
}

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1280, 800, "Voyager İzci");
    baslat(&durum);
#ifdef PLATFORM_WEB
    emscripten_set_main_loop(kare, 0, 1);
#else
    while (!WindowShouldClose()) kare();
    cisim_kapat();
    CloseWindow();
#endif
    return 0;
}
