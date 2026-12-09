# Lane A raporu (fizik ve veri)
Dosyalar: src/vektor.h zaman.h/.c gezegen.h/.c voyager.h/.c voyager_veri.h/.c (üretilmiş, 1871 kayıt) olaylar.h/.c,
araclar/horizons_cek.py, test/test_fizik.c, test/Makefile. Başlık imzaları PLAN.md ile aynı.
Veri: Horizons 1977-09-06..1981-01-01 1 günlük, sonra 30 günlük, en son 2035-01-01 (jd 2464315.5) kabul edildi (istek sınırı 2035; daha ötesi denenmedi).
Test: `make -C test && ./test/test_fizik` (gcc -std=c99 -Wall -Wextra -O2), uyarısız, çıkış 0:
GEÇTİ: 1979-03-05 Voyager-Jüpiter < 0.01 AU (0.00058)
GEÇTİ: 1980-11-12 Voyager-Satürn < 0.02 AU (0.01149)
GEÇTİ: 2000-01-01 Dünya-Güneş 0.98-1.02 AU (0.98331)
GEÇTİ: 2025-01-01 Voyager-Güneş 162-168 AU (165.69635)
GEÇTİ: tarih gidiş-dönüş (2443938.00000)
GEÇTİ: tarih metni (0.00000)
GEÇTİ: tablo sonrası uzatma sürekli (236.63062)
GEÇTİ: fırlatmada süreklilik (0.00000)
GEÇTİ: ilk kayıtta süreklilik (0.00000)
GEÇTİ: fırlatma öncesi Voyager Dünya'dadır (0.00000)
GEÇTİ: 6 olay, ilki fırlatma (6.00000)
Güncelleme: Satürn a kalibrasyonu KALDIRILDI (JPL Tablo 1 değerleri aynen). Satürn eşiği 0.02 AU, testte gerekçe yorumu var
(Tablo 1 Satürn hatası ~0.01 AU, logaritmik ölçekte görünmez). Fırlatma-ilk kayıt arası Dünya konumundan ilk kayda doğrusal geçiş (konum ve hız), süreksizlik testleri eklendi.
Riskler:
- Satürn konumu ~0.011 AU hatalı (Tablo 1 sınırı); Voyager 1980 geçişinde gerçekte 0.0008 AU civarı yaklaşır.
- Dünya = Dünya-Ay ağırlık merkezi elemanları. TDB/UT farkı yok sayıldı.
- Bugünkü Horizons karşılaştırması elle yapılmadı; tablo Horizons verisidir (2035-01-01'e kadar).
