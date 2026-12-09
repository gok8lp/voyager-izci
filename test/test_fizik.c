/* Fizik ve veri testleri: make -C test && ./test/test_fizik */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "gezegen.h"
#include "olaylar.h"
#include "voyager.h"
#include "zaman.h"

static int hata = 0;

static void kontrol(const char *ad, int tamam, double deger) {
    printf("%s: %s (%.5f)\n", tamam ? "GEÇTİ" : "KALDI", ad, deger);
    if (!tamam) hata++;
}

static double uzaklik(Konum a, Konum b) {
    return sqrt((a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y) + (a.z-b.z)*(a.z-b.z));
}

static double boy(Konum a) { Konum o = {0, 0, 0}; return uzaklik(a, o); }

int main(void) {
    double jd = jd_tarihten(1979, 3, 5, 12 + 5/60.0);
    double d = uzaklik(voyager_konumu(jd), gezegen_konumu(JUPITER, jd));
    kontrol("1979-03-05 Voyager-Jüpiter < 0.01 AU", d < 0.01, d);

    jd = jd_tarihten(1980, 11, 12, 23 + 46/60.0);
    d = uzaklik(voyager_konumu(jd), gezegen_konumu(SATURN, jd));
    /* JPL Tablo 1 yaklaşık elemanlarının Satürn hatası ~0.01 AU; ekranda logaritmik ölçekte görünmez */
    kontrol("1980-11-12 Voyager-Satürn < 0.02 AU", d < 0.02, d);

    jd = jd_tarihten(2000, 1, 1, 0);
    d = boy(gezegen_konumu(DUNYA, jd));
    kontrol("2000-01-01 Dünya-Güneş 0.98-1.02 AU", d > 0.98 && d < 1.02, d);

    jd = jd_tarihten(2025, 1, 1, 0);
    d = boy(voyager_konumu(jd));
    kontrol("2025-01-01 Voyager-Güneş 162-168 AU", d > 162 && d < 168, d);

    int y, a, g; char metin[16];
    jd = jd_tarihten(1979, 3, 5, 12);
    tarih_jdden(jd, &y, &a, &g);
    kontrol("tarih gidiş-dönüş", y == 1979 && a == 3 && g == 5, jd);
    tarih_metni(jd, metin, sizeof metin);
    kontrol("tarih metni", strcmp(metin, "1979-03-05") == 0, 0);

    d = boy(voyager_konumu(voyager_jd_tablo_sonu() + 3650));
    kontrol("tablo sonrası uzatma sürekli", d > boy(voyager_konumu(voyager_jd_tablo_sonu())), d);

    d = uzaklik(voyager_konumu(voyager_jd_firlatma() - 100), gezegen_konumu(DUNYA, voyager_jd_firlatma() - 100));
    Konum ilk = voyager_konumu(voyager_jd_firlatma() + 1e-9), son = voyager_konumu(voyager_jd_firlatma() - 1e-9);
    kontrol("fırlatmada süreklilik", uzaklik(ilk, son) < 1e-6, uzaklik(ilk, son));
    Konum k1 = voyager_konumu(jd_tarihten(1977, 9, 6, 0) - 1e-9), k2 = voyager_konumu(jd_tarihten(1977, 9, 6, 0) + 1e-9);
    kontrol("ilk kayıtta süreklilik", uzaklik(k1, k2) < 1e-6, uzaklik(k1, k2));
    kontrol("fırlatma öncesi Voyager Dünya'dadır", d < 1e-9, d);

    kontrol("6 olay, ilki fırlatma", olay_sayisi() == 6 && fabs(olay(0)->jd - voyager_jd_firlatma()) < 0.01,
            olay_sayisi());
    return hata ? 1 : 0;
}
