#include "cizim_sahne.h"
#include "cizim_etiket.h"
#include "cizim_cisim.h"
#include "cizim_iz.h"
#include "cizim_izgara.h"
#include "cizim_sonda.h"
#include "cizim_yildiz.h"
#include "olcek.h"
#include "voyager.h"
#include "yazi.h"
#include <math.h>

static void hedefi_uyarla(Durum *d)
{
    int w = (int)d->sahne.width, h = (int)d->sahne.height;
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    if (d->sahne_hedef.texture.id != 0 && d->sahne_hedef.texture.width == w &&
        d->sahne_hedef.texture.height == h)
        return;
    if (d->sahne_hedef.texture.id != 0) UnloadRenderTexture(d->sahne_hedef);
    d->sahne_hedef = LoadRenderTexture(w, h);
}

static void konumlari_hesapla(Durum *d)
{
    for (int g = 0; g < GEZEGEN_SAYISI; g++)
        d->gezegen_ekran[g] = olcek_konum(gezegen_konumu(g, d->jd), d->logaritmik);
    d->voyager_ekran = olcek_konum(voyager_konumu(d->jd), d->logaritmik);
}

/* Gezegen boyu (cizim_etiket.c de kullanır): gerçek yarıçapın log'u; Merkür 0.8 birim, Jüpiter ~2.6 birim. */
float gezegen_yaricapi(int g, float u)
{
    double oran = log10(gezegen_bilgi(g)->yaricap_km / 2440.0) / log10(69911.0 / 2440.0);
    return u * (0.8f + 1.8f * (float)oran);
}

static void cisimleri_ciz(const Durum *d)
{
    float u = d->mesafe * 0.0055f;  /* yakınlaşınca da ekranda aynı boyut */
    for (int g = 0; g < GEZEGEN_SAYISI; g++) {
        float r = gezegen_yaricapi(g, u);
        float donus = (float)fmod(d->jd * 360.0 / gezegen_bilgi(g)->donem_gun, 360.0);
        gezegen_ciz(g, d->gezegen_ekran[g], r, donus);
        if (g == DUNYA)
            DrawCircle3D(d->gezegen_ekran[g], r * 2.0f, (Vector3){1, 0, 0}, 90.0f,
                         Fade(RENK_METIN, 0.7f));
    }
    sonda_ciz(d);
    gunes_ciz(u * 3.4f, d->kamera);  /* en son: korona önceki nesnelerin üstüne harmanlanır */
}

void sahne_hazirla(Durum *d)
{
    yildiz_hazirla(d);
    iz_hazirla(d);
}

void sahne_ciz_hedefe(Durum *d)
{
    hedefi_uyarla(d);
    konumlari_hesapla(d);
    BeginTextureMode(d->sahne_hedef);
    ClearBackground(RENK_ZEMIN);
    BeginMode3D(d->kamera);
    yildiz_ciz(d);
    izgara_ciz(d);
    yorunge_ciz(d);
    dusum_ciz(d);
    iz_ciz(d, d->voyager_ekran);
    cisimleri_ciz(d);
    EndMode3D();
    EndTextureMode();
}

void sahne_goster(Durum *d)
{
    Rectangle kaynak = {0, 0, d->sahne.width, -d->sahne.height};  /* RenderTexture ters */
    DrawTexturePro(d->sahne_hedef.texture, kaynak, d->sahne, (Vector2){0, 0}, 0.0f, WHITE);

    BeginScissorMode((int)d->sahne.x, (int)d->sahne.y, (int)d->sahne.width, (int)d->sahne.height);
    etiketler_ciz(d);
    EndScissorMode();
}
