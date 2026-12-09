#include "olaylar.h"
#include "zaman.h"

#define SAYI 6

static Olay liste[SAYI];

static void doldur(void) {
    static const struct { int y, a, g; double saat; const char *ad, *aciklama; } t[SAYI] = {
        {1977, 9, 5, 12 + 56 / 60.0, "Fırlatma", "Voyager 1 Cape Canaveral'dan Titan IIIE roketiyle fırlatıldı."},
        {1979, 3, 5, 12 + 5 / 60.0, "Jüpiter", "Jüpiter'e en yakın geçiş; Io'daki yanardağlar keşfedildi."},
        {1980, 11, 12, 23 + 46 / 60.0, "Satürn", "Satürn'e en yakın geçiş; Titan'ın kalın atmosferi görüldü."},
        {1990, 2, 14, 0, "Soluk Mavi Nokta", "Dünya'nın 6 milyar km'den çekilen portresi."},
        {2004, 12, 16, 0, "Sonlanma şoku", "Güneş rüzgârı yavaşlayıp yıldızlararası ortamla karşılaştı."},
        {2012, 8, 25, 0, "Yıldızlararası uzay", "Heliyopozu geçip yıldızlararası uzaya giren ilk insan yapımı araç."},
    };
    for (int i = 0; i < SAYI; i++) {
        liste[i].jd = jd_tarihten(t[i].y, t[i].a, t[i].g, t[i].saat);
        liste[i].ad = t[i].ad;
        liste[i].aciklama = t[i].aciklama;
    }
}

int olay_sayisi(void) { return SAYI; }

const Olay *olay(int i) {
    if (i < 0 || i >= SAYI) return 0;
    if (!liste[0].ad) doldur();
    return &liste[i];
}
