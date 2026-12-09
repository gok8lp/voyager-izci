# F2 raporu: sahne derinliği ve kamera
Açılan skill'ler: ozgun-is, frontend-design, ponytail.
Yön (5 satır): "görev kontrol defteri" çizgi dili korundu; derinlik ızgara + düşüm çizgisiyle (renk/ışık değil, geometri) verildi; tek imza: Voyager çanağı hep Dünya'ya bakar. Slop denetimi: neon/gradyan/emoji yok, 0 işaret.
Dosyalar: src/cizim_izgara.c/.h (6 halka 1/5/10/50/100/150 AU + 30° radyal, düşüm çizgisi + işaret halkası), src/cizim_sonda.c/.h (altıgen gövde, 20 kenarlı çanak, direk, RTG kolu; DrawCylinderEx ile, rlDisableBackfaceCulling), src/cizim_sahne.c (F1 çağrıları, log yarıçap, dönüş jd*360/dönem), src/kamera.c (25°, atalet, log uzayında yumuşak zoom, üstel hedef geçişi, pitch ±85°), src/girdi.c (zoom hedef_mesafe'ye, atalet hızı), src/main.c (cisim_baslat/kapat), src/durum.h (hedef_mesafe, yaw_hizi, pitch_hizi).
Derleme: sunucuda ~/ai-sandbox/projeler/f2-deneme, F1 yerine src/ içi geçici stub (yalnız sunucuda); make web uyarısız (-Wall -Wextra), index.* üretildi. Tarayıcıda görsel doğrulama YAPILMADI.
Commit: F1 ile birlikte entegre edildi, derleme 0 uyarı, tarayıcıda (masaüstü+mobil) konsol hatasız.
Riskler: gezegen dönüşü yörünge dönemine göre (spec): gerçek zamanda durağan görünür; sonda boyutu mesafe*0.0065 (görsel ayar gerekebilir); F1 imzası değişirse cizim_sahne.c uyarlanır; Voyager==Dünya (fırlatma öncesi) yönü varsayılan +x.
