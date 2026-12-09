#include "doku.h"
#include "gezegen.h"
#include "raymath.h"
#include <math.h>

#define GEN 256
#define YUK 128
#define KARE 128

typedef Color (*PikselFn)(float u, float v, int gezegen);

/* ---- gürültü: x ekseninde periyodik, sabit tohumlu (dikiş izi yok) ---- */

static float karma(int x, int y, int periyot)
{
    unsigned h = (unsigned)(x % periyot) * 374761393u + (unsigned)y * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return (float)((h ^ (h >> 16)) & 0xffffu) / 65535.0f;
}

static float gurultu(float x, float y, int periyot)
{
    int xi = (int)x, yi = (int)y;
    float fx = x - (float)xi, fy = y - (float)yi;
    fx = fx * fx * (3.0f - 2.0f * fx);
    fy = fy * fy * (3.0f - 2.0f * fy);
    float ust = Lerp(karma(xi, yi, periyot), karma(xi + 1, yi, periyot), fx);
    float alt = Lerp(karma(xi, yi + 1, periyot), karma(xi + 1, yi + 1, periyot), fx);
    return Lerp(ust, alt, fy);
}

static float fbm(float u, float v)
{
    float toplam = 0.0f, genlik = 1.0f;
    int f = 1;
    for (int o = 0; o < 4; o++, f *= 2, genlik *= 0.5f)
        toplam += genlik * gurultu(u * 4.0f * (float)f, v * 2.0f * (float)f, 4 * f);
    return toplam / 1.875f;
}

/* ---- renk yardımcıları ---- */

static Color renk(float r, float g, float b)
{
    return (Color){(unsigned char)Clamp(r, 0, 255), (unsigned char)Clamp(g, 0, 255),
                   (unsigned char)Clamp(b, 0, 255), 255};
}

static Color karisim(Color a, Color b, float t)
{
    return renk(Lerp(a.r, b.r, t), Lerp(a.g, b.g, t), Lerp(a.b, b.b, t));
}

static Color parlat(Color c, float k) { return renk(c.r * k, c.g * k, c.b * k); }

/* ---- gezegen yüzeyleri ---- */

static Color dunya(float u, float v, float n)
{
    const Color okyanus = {26, 62, 112, 255}, sig = {48, 96, 140, 255};
    const Color yesil = {66, 100, 58, 255}, kahve = {118, 98, 70, 255};
    float k = gurultu(u * 16.0f, v * 8.0f + 7.0f, 16);
    Color c = (n > 0.52f) ? karisim(yesil, kahve, Clamp((k - 0.4f) * 3.0f, 0, 1))
                          : karisim(okyanus, sig, Clamp((n - 0.4f) * 8.0f, 0, 1));
    float kutup = fabsf(v - 0.5f) * 2.0f;
    if (kutup > 0.86f + 0.08f * k) c = karisim(c, (Color){235, 238, 240, 255}, 0.9f);
    return c;
}

static Color bant(int g, float v, float n, Color taban)
{
    float sik = (g == JUPITER) ? 15.0f : 9.0f, guc = (g == JUPITER) ? 0.45f : 0.2f;
    float s = 0.5f + 0.5f * sinf(v * PI * sik + n * 4.0f);
    Color c = karisim(parlat(taban, 1.0f - guc), parlat(taban, 1.0f + guc * 0.4f), s);
    return parlat(c, 0.92f + 0.16f * n);
}

static Color gezegen_pikseli(float u, float v, int g)
{
    const GezegenBilgi *b = gezegen_bilgi(g);
    Color taban = {b->r, b->g, b->b, 255};
    float n = fbm(u, v);
    switch (g) {
    case DUNYA: return dunya(u, v, n);
    case JUPITER:
    case SATURN: return bant(g, v, n, taban);
    case URANUS:
    case NEPTUN: return parlat(taban, 0.95f + 0.07f * sinf(v * PI * 8.0f + n * 2.0f));
    case MARS: {
        Color c = parlat(taban, 0.75f + 0.5f * n);
        return (fabsf(v - 0.5f) > 0.45f) ? karisim(c, (Color){225, 215, 205, 255}, 0.45f) : c;
    }
    case VENUS: return parlat(taban, 0.88f + 0.24f * n);
    default: return parlat(taban, 0.7f + 0.6f * n);
    }
}

/* ---- Güneş diski, korona, Satürn halkası ---- */

static float yaricapsal(float u, float v) { return sqrtf((u * 2 - 1) * (u * 2 - 1) + (v * 2 - 1) * (v * 2 - 1)); }

static Color gunes_pikseli(float u, float v, int g)
{
    (void)g;
    float ro = yaricapsal(u, v);
    float kenar = 1.0f - sqrtf(Clamp(1.0f - ro * ro, 0, 1));  /* 0 merkez, 1 kenar */
    Color c = karisim((Color){255, 246, 214, 255}, (Color){238, 150, 58, 255}, kenar);
    c = parlat(c, 1.0f - 0.55f * kenar);
    c.a = (unsigned char)(255.0f * Clamp((1.0f - ro) / 0.03f, 0, 1));
    return c;
}

static Color korona_pikseli(float u, float v, int g)
{
    (void)g;
    float a = powf(Clamp(1.0f - yaricapsal(u, v), 0, 1), 2.4f) * 0.85f;
    Color c = {255, 214, 130, (unsigned char)(255.0f * a)};
    return c;
}

static Color halka_pikseli(float u, float v, int g)
{
    (void)v;
    (void)g;
    float a = 0.18f;                                /* C halkası */
    if (u >= 0.97f) a = 0.0f;
    else if (u >= 0.73f) a = 0.55f;                 /* A */
    else if (u >= 0.65f) a = 0.08f;                 /* Cassini aralığı */
    else if (u >= 0.23f) a = 0.75f;                 /* B */
    float n = gurultu(u * 40.0f, 1.0f, 40);
    Color c = karisim((Color){190, 172, 140, 255}, (Color){222, 206, 176, 255}, n);
    c.a = (unsigned char)(255.0f * Clamp(a * (0.75f + 0.5f * n), 0, 1));
    return c;
}

/* ---- ortak üretici ---- */

static Texture2D uret(int w, int h, PikselFn f, int gezegen)
{
    Image img = GenImageColor(w, h, BLANK);
    Color *p = (Color *)img.data;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            p[y * w + x] = f(((float)x + 0.5f) / (float)w, ((float)y + 0.5f) / (float)h, gezegen);
    Texture2D t = LoadTextureFromImage(img);
    UnloadImage(img);
    SetTextureFilter(t, TEXTURE_FILTER_BILINEAR);  /* mipmap yok: WebGL1'de 2^n olmayan için güvenli */
    return t;
}

Texture2D doku_gezegen(int g) { return uret(GEN, YUK, gezegen_pikseli, g); }
Texture2D doku_gunes(void) { return uret(KARE, KARE, gunes_pikseli, 0); }
Texture2D doku_korona(void) { return uret(KARE, KARE, korona_pikseli, 0); }
Texture2D doku_halka(void) { return uret(KARE, KARE, halka_pikseli, 0); }
