Lane B: görüntü ve arayüz (C99 + raylib 5.5, Emscripten hedefli). Çalışma dizini: /home/gokalp/Projects/voyager-izci
Önce PLAN.md'yi oku. Önce frontend-design ve ponytail skill'lerini aç (varsa). Bu, yalnız C ile yazılmış Voyager 1 izleme simülatörünün arayüzü.
Lane A (başka ajan) aynı anda src/vektor.h, zaman.*, gezegen.*, voyager.*, voyager_veri.*, olaylar.* dosyalarını yazıyor: bunlara DOKUNMA, yalnız PLAN.md'deki imzalara göre kullan. Derlemek için laptopta araç yok; derleme sonra sunucuda yapılacak. Kodu dikkatle, raylib 5.5 API'sine uygun yaz.
OWNS: src/main.c, src/durum.h, src/kamera.c/.h, src/olcek.c/.h, src/cizim_*.c/.h, src/arayuz_*.c/.h, src/girdi.c/.h, src/yazi.c/.h, web/kabuk.html, Makefile, _lanes/B-rapor.md
DO-NOT-TOUCH: PLAN.md, assets/, araclar/, test/, Lane A dosyaları.
İstenen davranış:
- 3B sahne: Güneş, 8 gezegen (yörünge çizgileri + o tarihteki konum, ad etiketi), Dünya belirgin; Voyager 1 altın rengi nokta + fırlatmadan o ana kadar iz çizgisi (iz örneklerini 2 günlük/sonra seyrek adımlarla önceden hesapla). Arka planda sabit tohumlu soluk yıldızlar.
- Ölçek: PLAN.md'deki logaritmik ölçek varsayılan; düğmeyle doğrusal ölçeğe geçiş (src/olcek.c).
- Kamera (src/kamera.c): Güneş'e bakan yörünge kamerası; sürükle döndür, tekerlek/iki parmak sıkıştırma yakınlaştır; "Voyager'ı takip et" modu.
- Zaman: oynat/duraklat, hız seçenekleri (1 gün/sn, 30 gün/sn, 1 yıl/sn; gerçek zaman = 1 sn/sn), zaman çizelgesi kaydırıcısı 1977-09-05..2035-01-01, olay düğmeleri (olaylar.h) ve "Bugün" (jd_simdi). Açılışta bugünkü tarih, duraklatılmış değil gerçek zamanlı akış.
- Bilgi paneli: tarih, Güneş'e uzaklık (AU ve milyar km), Dünya'ya uzaklık, ışığın Dünya'ya ulaşma süresi (sa:dk), hız km/s, seçili olayın açıklaması.
- Yerleşim: GetScreenWidth/Height'a göre; dikey mobil (genişlik < 700) ise panel altta, düğmeler büyük (en az 44 px dokunma alanı); yatay/masaüstünde panel solda. Pencere yeniden boyutlanınca uyum (FLAG_WINDOW_RESIZABLE; web'de kabuk canvas'ı tam ekran yapar ve Emscripten tarafında boyutu C'den emscripten_get_canvas_element_size/ ya da EM_JS olmadan GetScreenWidth ile takip et; gerekirse emscripten_set_resize_callback ile SetWindowSize).
- Dokunma: GetTouchPointCount, GetTouchPosition ile tek parmak döndürme, iki parmak sıkıştırma; düğmeye basış kamerayı döndürmesin.
- Yazı (src/yazi.c): assets/DejaVuSansMono.ttf ve -Bold, LoadFontEx ile ASCII + "ğüşıöçĞÜŞİÖÇ°·" kod noktaları (LoadCodepoints kullan), boyut 32, SetTextureFilter BILINEAR.
- Görsel yön PLAN.md "Görsel yön": koyu zemin, ince çizgiler, altın Voyager. Neon, gradyan yazı, emoji, büyük harf+harf aralığı etiketleri yok. Sade, okunur.
- main.c: emscripten'de emscripten_set_main_loop(kare, 0, 1); masaüstünde while döngüsü (#ifdef PLATFORM_WEB / __EMSCRIPTEN__).
- web/kabuk.html: minimal Emscripten shell (--shell-file): viewport meta (width=device-width, initial-scale=1, viewport-fit=cover), tam ekran canvas, touch-action:none, siyah zemin, "Yükleniyor" yazısı, {{{ SCRIPT }}}. Harici kaynak, satır içi stil dışında JS kodu en az; inline script YOK (CSP script-src 'self') — Emscripten'in Module tanımı için gerekirse ayrı web/kabuk.js dosyası yaz ve --pre-js ile göm.
- Makefile: `make web` hedefi: emcc -std=c99 -Wall -Wextra -O2 src/*.c -I$(RAYLIB)/include $(RAYLIB)/lib/libraylib.a -sUSE_GLFW=3 -sALLOW_MEMORY_GROWTH=1 -DPLATFORM_WEB --preload-file assets --shell-file web/kabuk.html -o build/index.html ; `make native` (gcc + sistem raylib, -lraylib -lm) isteğe bağlı.
- Kurallar: her dosya ~250 satırı geçmesin, kısa fonksiyonlar, Türkçe açıklayıcı adlar, sade kod. Global durum src/durum.h'deki tek bir struct'ta.
Bitince _lanes/B-rapor.md yaz: dosya listesi (satır sayılarıyla), kullanılan raylib/emscripten API'leri, derlenmemiş olduğu için riskli gördüğün noktalar. En çok 30 satır.
