#include "cizim_sahne.h"
#include "cizim_etiket.h"
#include "cizim_iz.h"
#include "cizim_yildiz.h"
#include "olcek.h"
#include "voyager.h"
#include "yazi.h"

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

static void cisimleri_ciz(const Durum *d)
{
    float u = d->mesafe * 0.006f;  /* yakınlaşınca da ekranda aynı boyut */
    DrawSphereEx((Vector3){0, 0, 0}, u * 2.5f, 12, 12, (Color){242, 217, 139, 255});
    for (int g = 0; g < GEZEGEN_SAYISI; g++) {
        const GezegenBilgi *b = gezegen_bilgi(g);
        float r = (g == DUNYA) ? u * 1.7f : u;
        DrawSphereEx(d->gezegen_ekran[g], r, 8, 8, (Color){b->r, b->g, b->b, 255});
        if (g == DUNYA)
            DrawCircle3D(d->gezegen_ekran[g], r * 2.6f, (Vector3){1, 0, 0}, 90.0f,
                         Fade(RENK_METIN, 0.7f));
    }
    DrawSphereEx(d->voyager_ekran, u * 1.3f, 8, 8, RENK_ALTIN);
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
    yorunge_ciz(d);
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
