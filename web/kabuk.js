// --pre-js ile gömülür; satır içi script yok (CSP script-src 'self'). baslat.js önce yüklenir.
window.__voyagerJs = 1;
Module.canvas = document.getElementById("canvas");
var kutu = document.getElementById("yukleniyor");
var yazi = document.getElementById("yazi");
var sonDurum = "", hataVar = false, bitti = false, zamanAsimi, uyarilar = [];
var tani = window.voyagerTani;
tani("a2", "aşama 2: index.js çalıştı");

// Hata mesajını kutuda göster (seçilebilir); yükleme bitmişse dokunma.
function hataGoster(baslik, ayrinti) {
  if (bitti) return;
  hataVar = true;
  kutu.style.display = "flex";
  kutu.style.pointerEvents = "auto";
  yazi.style.whiteSpace = "pre-wrap";
  yazi.textContent = baslik + (ayrinti ? "\n" + String(ayrinti).slice(0, 200) : "");
}

// push: paketleyicinin preRun adımını (veri yükleme) ezme.
(Module.preRun = Module.preRun || []).push(function () { tani("a3", "aşama 3: çalışma öncesi (preRun)"); });
Module.monitorRunDependencies = function (n) {
  tani("a3", "aşama 3: veri/wasm indiriliyor (kalan bağımlılık " + n + ")");
};
Module.onRuntimeInitialized = function () { tani("a4", "aşama 4: wasm hazır"); };

// Emscripten yükleme bitince setStatus('') çağırır.
Module.setStatus = function (metin) {
  if (metin) sonDurum = metin; else { bitti = !hataVar; clearTimeout(zamanAsimi); if (bitti && window.voyagerSayacDur) window.voyagerSayacDur(); }
  if (bitti) { kutu.style.display = "none"; return; }
  if (hataVar) return;
  if (metin) tani("d1", metin);
  var m = /Downloading data\.\.\. \((\d+)\/(\d+)\)/.exec(metin || "");
  if (m && +m[2] > 0) yazi.textContent = "Yükleniyor %" + Math.floor(100 * m[1] / m[2]);
};

Module.onAbort = function (neden) { hataGoster("Uygulama durdu (abort).", neden); };
// raylib stdout'a yazar (GLFW/WebGL bağlam hataları dahil): WARNING/ERROR satırları tanıya.
Module.print = function () {
  var s = Array.prototype.join.call(arguments, " ");
  console.log(s);
  if (/WARNING|ERROR/.test(s)) {
    uyarilar = uyarilar.concat(s.slice(0, 100)).slice(-4);
    tani("c1", uyarilar.join("\n"));
  }
};
var eskiErr = Module.printErr || console.error.bind(console);
Module.printErr = function () {
  var s = Array.prototype.join.call(arguments, " ");
  if (/abort|error|failed|RuntimeError/i.test(s)) hataGoster("Yükleme hatası.", s);
  eskiErr(s);
};
window.addEventListener("error", function (e) { if (e.message) hataGoster("Beklenmeyen hata.", e.message); });
window.addEventListener("unhandledrejection", function (e) {
  hataGoster("Beklenmeyen hata.", e.reason && (e.reason.message || e.reason));
});

if (typeof WebAssembly === "undefined") hataGoster("Bu tarayıcı WebAssembly desteklemiyor");
else if (!/WebGL: var/.test(document.getElementById("tani").textContent)) hataGoster("WebGL kapalı ya da desteklenmiyor");

zamanAsimi = setTimeout(function () {
  if (bitti || hataVar) return;
  kutu.style.pointerEvents = "auto";
  yazi.style.whiteSpace = "pre-wrap";
  yazi.textContent = "Yükleme uzun sürdü. Sayfayı yenileyin; sürerse aşağıdaki satırları bildirin.\n" + "Aşama: " + window.voyagerAsama + "\n" + sonDurum;
}, 45000);
