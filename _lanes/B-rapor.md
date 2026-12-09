# Lane B raporu (derlenmedi)
Dosyalar (satır): durum.h 62, main.c 84, kamera.c/.h 36/10, olcek.c/.h 14/10, girdi.c/.h 53/10, yazi.c/.h 61/13,
cizim_sahne.c/.h 85/10, cizim_iz.c/.h 58/12, cizim_yildiz.c/.h 39/9, arayuz_duzen.c/.h 46/13,
arayuz_kontrol.c/.h 88/9, arayuz_panel.c/.h 79/9, web/kabuk.html 21, web/kabuk.js 6, Makefile 23.
Lane A başlıkları: vektor.h, gezegen.h, voyager.h, zaman.h, olaylar.h (yalnız PLAN imzaları).
raylib API: InitWindow, SetConfigFlags, LoadFontEx, LoadCodepoints/UnloadCodepoints, SetTextureFilter, DrawTextEx,
MeasureTextEx, LoadRenderTexture/UnloadRenderTexture, BeginTextureMode, BeginMode3D, DrawSphereEx, DrawCube,
DrawLine3D, DrawCircle3D, GetWorldToScreenEx, DrawTexturePro, BeginScissorMode, GetTouchPointCount,
GetTouchPosition, GetMousePosition, IsMouseButtonDown, GetMouseWheelMove, IsKeyPressed, GetFrameTime, SetWindowSize.
Emscripten: emscripten_set_main_loop, emscripten_get_element_css_size("#kap"); kabuk.js: Module.canvas, Module.setStatus.
Tasarım: 3B sahne RenderTexture'a çizilir (panel yüzünden merkez kaymasın), etiketler ekranda scissor ile.
Riskler (derlenmedi, çalıştırılmadı):
1. Web boyut uyumu: SetWindowSize, Emscripten GLFW'de canvas stilini yazabilir; #kap kaplayıcısını izleyerek
   buna bağlı kalmadım ama pencere yeniden boyutlanınca titreme/döngü olursa buraya bak. HiDPI (devicePixelRatio) yok.
2. Dokunma: raylib web'de dokunma+fare birlikte gelir; girdi.c dokunma varsa yalnız dokunmayı okur. Cihazda doğrula.
3. Yıldızlar DrawCube ile (DrawPoint3D uzakta görünmez); MSAA yok, ince çizgiler tırtıklı olabilir.
4. Yazı: ASCII + istenen karakterlere ek olarak – — ’ de yüklendi; Lane A açıklamalarında başka simge varsa '?' çıkar.
5. Mobil dikey panel yüksekliği min(%68, 540 px); kısa ekranda olay açıklaması kesilir. Yatay telefonda (genişlik>=700,
   yükseklik<~430) panel taşar, kaydırma yok.
6. Orijinal plan eşlemesi (z=ekliptik y) aynalı görünüm verir; PLAN'a uyuldu.
7. Doğrusal ölçek katsayısı 0.15 ekran/AU (Voyager ~25 birim); Güneş küresi yakın gezegenleri örter, yakınlaştırınca çözülür.
8. Makefile RAYLIB varsayılanı `raylib` (göreli); sunucuda RAYLIB=... verilmeli. native hedef sistem bağımlılıklarını (-lGL vb.) eklemez.
9. Lane A başlık adları/imzaları (gezegen_bilgi->ad UTF-8, olay->aciklama) sözleşmeye göre varsayıldı.
