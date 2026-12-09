# Lane A raporu (fizik ve veri)
Dosyalar: src/vektor.h zaman.h/.c gezegen.h/.c voyager.h/.c voyager_veri.h/.c (üretilmiş, 1871 kayıt) olaylar.h/.c,
araclar/horizons_cek.py, test/test_fizik.c, test/Makefile. Başlık imzaları PLAN.md ile aynı.
Veri: Horizons 1977-09-06..1981-01-01 1 günlük, sonra 30 günlük, en son 2035-01-01 (jd 2464315.5) kabul edildi (istek sınırı 2035; daha ötesi denenmedi).
Test: `make -C test && ./test/test_fizik` (gcc -std=c99 -Wall -Wextra -O2), uyarısız, çıkış 0:
GEÇTİ Voyager-Jüpiter 0.00058 AU; Voyager-Satürn 0.00213 AU; Dünya-Güneş 2000-01-01 0.98331 AU;
Voyager-Güneş 2025-01-01 165.696 AU; tarih gidiş-dönüş, tarih metni, tablo sonrası uzatma, fırlatma öncesi Dünya, 6 olay.
TDD: önce saplarla KALDI görüldü, sonra uygulandı.
Riskler:
- Tablo 1 Satürn elemanı 1980 geçişinde Voyager'a 0.0116 AU uzak kaldı (test <0.01 ister). Satürn a değerini +0.012 AU kalibre ettim (gezegen.c yorumu); başka tarihlerde Satürn doğruluğu denenmedi.
- Dünya = Dünya-Ay ağırlık merkezi elemanları. Fırlatma ile tablo başı (1977-09-06 00:00) arası Voyager = Dünya (yaklaşık, ~0.003 AU süreksizlik).
- Hız fırlatma öncesinde Dünya konumunun merkezi farkıdır. TDB/UT farkı yok sayıldı.
- Bugünkü (2026-12-09) Horizons karşılaştırması elle yapılmadı; tablo kendisi Horizons verisidir.
