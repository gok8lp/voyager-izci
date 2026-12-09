#include "cizim_etiket.h"
#include "cizim_sahne.h"
#include "yazi.h"
#include <math.h>

#define ETIKET_MAX 16
#define ETIKET_PAY 3.0f

typedef struct {
    Rectangle yerlesen[ETIKET_MAX];
    int sayi;
} Yerlesim;

/* Kameranın önündeyse ekran noktasını verir. */
static int ekrana(const Durum *d, Vector3 p, Vector2 *e)
{
    Vector3 k = d->kamera.position, h = d->kamera.target;
    float onde = (p.x - k.x) * (h.x - k.x) + (p.y - k.y) * (h.y - k.y) + (p.z - k.z) * (h.z - k.z);
    if (onde <= 0.0f) return 0;
    *e = GetWorldToScreenEx(p, d->kamera, (int)d->sahne.width, (int)d->sahne.height);
    return 1;
}

static int cakisiyor(const Yerlesim *y, Rectangle r)
{
    for (int i = 0; i < y->sayi; i++)
        if (CheckCollisionRecs(y->yerlesen[i], r)) return 1;
    return 0;
}

/* Cismin ekrandaki yarıçapı (piksel); etiket cismin üstüne binmesin. */
static float piksel_yaricap(const Durum *d, Vector3 p, float r)
{
    Vector3 k = d->kamera.position;
    float uz = sqrtf((p.x - k.x) * (p.x - k.x) + (p.y - k.y) * (p.y - k.y) + (p.z - k.z) * (p.z - k.z));
    return uz > 1e-4f ? r * d->sahne.height / (0.828f * uz) : 0.0f;
}

static void etiket(const Durum *d, Yerlesim *y, Vector3 p, float cisim_r, const char *metin, Color renk, int kalin)
{
    Vector2 e;
    float pr = piksel_yaricap(d, p, cisim_r);
    if (y->sayi >= ETIKET_MAX || !ekrana(d, p, &e)) return;
    float boyut = 14.0f * d->ui, gen = yazi_genislik(d, metin, boyut, kalin);
    Vector2 konum = {d->sahne.x + e.x + 8.0f + pr, d->sahne.y + e.y - 18.0f * d->ui - pr * 0.5f};
    Rectangle r = {konum.x - ETIKET_PAY, konum.y - ETIKET_PAY, gen + 2 * ETIKET_PAY,
                   boyut + 2 * ETIKET_PAY};
    if (r.x + r.width > d->sahne.x + d->sahne.width || r.y < d->sahne.y) return;  /* kesilmesin */
    if (cakisiyor(y, r)) return;
    y->yerlesen[y->sayi++] = r;
    yazi_ciz(d, metin, konum, boyut, renk, kalin);
}

void etiketler_ciz(const Durum *d)
{
    /* Öncelik: Voyager 1 > Dünya > Güneş > dış gezegenler > iç gezegenler. */
    static const int sira[] = {JUPITER, SATURN, URANUS, NEPTUN, MERKUR, VENUS, MARS};
    Yerlesim y = {.sayi = 0};
    float u = d->mesafe * 0.0055f;
    etiket(d, &y, d->voyager_ekran, 0.0f, "Voyager 1", RENK_ALTIN, 1);
    etiket(d, &y, d->gezegen_ekran[DUNYA], gezegen_yaricapi(DUNYA, u) * 2.0f, gezegen_bilgi(DUNYA)->ad, RENK_METIN, 1);
    etiket(d, &y, (Vector3){0, 0, 0}, u * 3.4f, "Güneş", RENK_GRI, 0);
    for (int i = 0; i < (int)(sizeof sira / sizeof sira[0]); i++)
        etiket(d, &y, d->gezegen_ekran[sira[i]],
               gezegen_yaricapi(sira[i], u) * (sira[i] == SATURN ? 2.3f : 1.0f), gezegen_bilgi(sira[i])->ad, RENK_GRI, 0);
}
