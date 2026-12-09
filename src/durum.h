/* Uygulamanın tüm global durumu tek bir yapıda (main.c'de bir kez tanımlanır). */
#ifndef DURUM_H
#define DURUM_H

#include "raylib.h"
#include "vektor.h"
#include "gezegen.h"

#define IZ_MAX 3200
#define YORUNGE_NOKTA 128
#define YILDIZ_SAYISI 450

#define RENK_ZEMIN ((Color){7, 8, 11, 255})
#define RENK_ALTIN ((Color){217, 164, 65, 255})
#define RENK_METIN ((Color){232, 228, 218, 255})
#define RENK_GRI ((Color){138, 143, 152, 255})
#define RENK_CIZGI ((Color){58, 62, 70, 255})

typedef struct {
    /* zaman */
    double jd, jd_bas, jd_son;
    int oynuyor, hiz_sirasi, secili_olay;

    /* görünüm */
    int logaritmik, takip;
    float yaw, pitch, mesafe;
    float hedef_mesafe;           /* mesafe buna üstel yaklaşır */
    float yaw_hizi, pitch_hizi;   /* sürükleme ataleti, rad/sn */
    Vector3 hedef;
    Camera3D kamera;

    /* yerleşim */
    int dar;              /* dikey mobil: panel altta */
    float ui;             /* yazı ve düğme ölçeği */
    Rectangle panel, sahne;
    RenderTexture2D sahne_hedef;

    /* girdi */
    Vector2 imlec, onceki_imlec;
    int basili, basildi, surukle, kaydirici_aktif;
    float sikistirma;     /* iki parmak arası önceki uzaklık, 0 = yok */

    /* yazı tipleri */
    Font yazi, kalin;

    /* önceden hesaplanan veri */
    Konum yorunge[GEZEGEN_SAYISI][YORUNGE_NOKTA];
    Konum iz[IZ_MAX];
    double iz_jd[IZ_MAX];
    int iz_sayisi;
    Vector3 yildiz[YILDIZ_SAYISI];

    /* her karede hesaplanan ekran konumları */
    Vector3 gezegen_ekran[GEZEGEN_SAYISI], voyager_ekran;
} Durum;

/* Seçili hız, gün/saniye: gerçek zaman, 1 gün, 30 gün, 1 yıl. */
static inline double durum_hizi(const Durum *d)
{
    static const double hizlar[4] = {1.0 / 86400.0, 1.0, 30.0, 365.25};
    return hizlar[d->hiz_sirasi];
}

#endif
