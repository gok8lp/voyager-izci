# F1 raporu: cisimlerin 3B görünümü

Açılan skill'ler: ozgun-is, frontend-design, ponytail (hepsi açıldı; brainstorming/unslop atlandı, iş arayüz değil render kodu).

## Dosyalar (satır)
- src/cizim_cisim.c 126, cizim_cisim.h 11 (sözleşme aynen)
- src/isik.c 70, isik.h 9 (GLSL 100 web / 330 masaüstü, ortam 0.08)
- src/doku.c 154, doku.h 12 (gezegen 256x128; Güneş, korona, halka 128x128)

## Derleme kontrolü
YAPILMADI: ssh flugelserver izni reddedildi (onay gerekti). Derlenmemiş kod; ilk `make web` uyarılarını F2/lider düzeltmeli.
Elle denetlenen: -Wextra için kullanılmayan parametreler `(void)` ile işaretli, `math.h` eklendi.

## F2'nin bilmesi gerekenler
- `cisim_baslat()`: InitWindow'dan sonra, ana döngüden önce bir kez (sahne_hazirla içinde de olur). `cisim_kapat()`: CloseWindow'dan önce.
- Çağrı yeri: BeginMode3D içinde. Sıra: önce yıldız/yörünge/iz, sonra gezegen_ciz'ler, EN SON gunes_ciz (korona derinliğe yazmaz, önceki nesnelerin üstüne harmanlanır).
- gunes_ciz: iki billboard (korona 6r genişlik, disk 2r). Disk derinliğe yazar, korona yazmaz.
- Satürn halkası gezegen_ciz içinde otomatik; derinlik yazmadan, çift yüzlü çizilir. Çizim sonrası culling/depth mask geri açılır.
- gezegen_ciz dönüşü kutup ekseni etrafında; eksen eğimi içeride (Dünya 23.4, Mars 25, Satürn 27).
- Işık yönü gezegen merkezinden orijine (Güneş sabit orijinde). Log ölçekte de çalışır.
- Eski DrawSphereEx çağrılarını kaldır; küre yarıçapı doğrudan `yaricap` (birim küre ölçeklenir).

## Riskler
- Derleme/çalışma denenmedi. En olası sorunlar: UnloadModel'in paylaşılan shader/dokuyu boşaltması (varsayılana çevirerek önlendi), 5.5 başlıklarında rlGetShaderIdDefault/rlGetTextureIdDefault adları.
- Disk billboard köşeleri saydam ama derinliğe yazar: Güneş'in hemen arkasındaki çizgilerin küçük bir kare bölgesi kesilebilir.
- Halka gölgesi/gezegen gölgesi yok; halka ışıklı değil (varsayılan shader), sönük renkli.
- Merkez ışık yönü: kürenin tüm noktaları için aynı (planet merkezine göre); fark görsel olarak ihmal edilebilir.
- Doku üretimi açılışta 8x256x128 piksel döngüsü; mobilde ~birkaç ms.
