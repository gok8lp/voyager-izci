# Voyager İzci: plan ve modül sözleşmesi

İstek (Gökalp, 2026-12-09): Voyager 1'i izlenebilen, yalnız C ile yazılmış, arayüzlü bir simülatör.
Gezegenler ve Dünya görünür. Mobilde de çalışır. Sunucuda web sitesi olarak yayınlanır.

## Teknik karar
- Dil: C99. Grafik: raylib 5.5 (C kütüphanesi). Web: Emscripten ile WebAssembly.
- Yayın: https://gokalpgoksu.com/voyager/ (giris nginx statik, /hafta/ ile aynı yöntem).
- HTML kabuk yalnız canvas'ı taşır; tüm arayüz ve mantık C'de.
- Derleme flugelserver `~/ai-sandbox` içinde Docker'da (laptopa araç kurulmaz).
- Kod kuralı: her dosya kısa (en çok ~250 satır), tek iş, Türkçe ve açıklayıcı adlar, sade kod.

## Koordinat ve birim
- Güneş merkezli, J2000 ekliptik düzlemi. Uzunluk AU, zaman Julian Day (TDB≈UT farkı yok sayılır).
- Ekranda: x ekliptik x, z = ekliptik y, y = ekliptik z (raylib y yukarı).
- Ölçek: varsayılan logaritmik yarıçap `r_ekran = 10 * log10(1 + r_AU / 0.3)` (yön korunur). Doğrusal ölçek seçeneği de var.

## Modüller ve sahipler

### Lane A (fizik ve veri, raylib KULLANMAZ): `src/zaman.*`, `src/gezegen.*`, `src/voyager.*`, `src/voyager_veri.*`, `src/olaylar.*`, `araclar/horizons_cek.py`, `test/test_fizik.c`

```c
/* src/vektor.h (Lane A yazar) */
typedef struct { double x, y, z; } Konum;      /* AU */

/* src/zaman.h */
double jd_tarihten(int yil, int ay, int gun, double saat);   /* UT saat 0..24 */
void   tarih_jdden(double jd, int *yil, int *ay, int *gun);
void   tarih_metni(double jd, char *tampon, int boyut);        /* "1979-03-05" */
double jd_simdi(void);  /* time(NULL)'dan */

/* src/gezegen.h  (JPL Standish yaklaşık Kepler elemanları, 1800-2050) */
enum { MERKUR, VENUS, DUNYA, MARS, JUPITER, SATURN, URANUS, NEPTUN, GEZEGEN_SAYISI };
typedef struct {
    const char *ad;            /* "Merkür", "Venüs", "Dünya", ... */
    unsigned char r, g, b;     /* görünüm rengi */
    double yaricap_km;
    double donem_gun;          /* yörünge dönemi */
} GezegenBilgi;
const GezegenBilgi *gezegen_bilgi(int gezegen);
Konum gezegen_konumu(int gezegen, double jd);

/* src/voyager.h  (JPL Horizons tablosundan Hermite ara değerleme) */
Konum  voyager_konumu(double jd);   /* fırlatmadan önce Dünya konumu */
Konum  voyager_hizi(double jd);     /* AU/gün */
double voyager_jd_firlatma(void);   /* 1977-09-05 12:56 UT */
double voyager_jd_tablo_sonu(void); /* sonrası doğrusal uzatma */

/* src/olaylar.h */
typedef struct { double jd; const char *ad; const char *aciklama; } Olay;
int         olay_sayisi(void);
const Olay *olay(int i);   /* Fırlatma, Jüpiter, Satürn, Soluk Mavi Nokta, Sonlanma şoku, Yıldızlararası uzay */
```

### Lane B (görüntü ve arayüz, raylib): `src/main.c`, `src/durum.h`, `src/kamera.*`, `src/olcek.*`, `src/cizim_*.c/h`, `src/arayuz_*.c/h`, `src/girdi.*`, `src/yazi.*`, `web/kabuk.html`, `Makefile`
Lane A başlıklarını kullanır, değiştirmez.

### Lane C (derleme ortamı, sunucu): `~/ai-sandbox/araclar/emsdk/`, `~/ai-sandbox/web-c-calistir.sh`, README bölümü.

## Görsel yön
"Görev kontrol defteri": koyu zemin (#07080b), ince 1 px çizgiler, Voyager ve izi altın plak rengi (#d9a441),
metin kırık beyaz (#e8e4da), ikincil gri (#8a8f98). Neon parıltı, mor gradyan, emoji yok.
Yazı tipi: assets/DejaVuSansMono.ttf (Türkçe karakterli; ğüşıöçĞÜŞİÖÇ kod noktaları yüklenir).

## Kabul ölçütleri (bütün)
1. `make web` → `build/index.html`, `.js`, `.wasm`, `.data` üretir; uyarısız derlenir (-Wall -Wextra).
2. Tarayıcıda (masaüstü 1280x800 ve mobil 390x844) açılır, konsol hatası yok.
3. Bugünkü tarihte Voyager 1'in Güneş'e uzaklığı JPL Horizons değerinden %1'den az sapar.
4. 1979-03-05'te Voyager Jüpiter'e 0.01 AU'dan yakın, 1980-11-12'de Satürn'e 0.01 AU'dan yakın.
5. Dokunmatik: tek parmak döndürür, iki parmak yakınlaştırır; düğmeler en az 44 px.
