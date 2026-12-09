// --pre-js ile gömülür; satır içi script yok (CSP script-src 'self').
Module.canvas = document.getElementById("canvas");
var kutu = document.getElementById("yukleniyor");
var sonDurum = "", hataVar = false, bitti = false;

// Hata mesajını kutuda göster (seçilebilir); yükleme bitmişse dokunma.
function hataGoster(baslik, ayrinti) {
  if (bitti) return;
  hataVar = true;
  kutu.style.display = "flex";
  kutu.style.pointerEvents = "auto";
  kutu.style.userSelect = "text";
  kutu.style.flexDirection = "column";
  kutu.style.padding = "16px";
  kutu.style.boxSizing = "border-box";
  kutu.style.textAlign = "center";
  kutu.style.overflowWrap = "anywhere";
  kutu.textContent = baslik + (ayrinti ? "\n" + String(ayrinti).slice(0, 200) : "");
  kutu.style.whiteSpace = "pre-wrap";
}

// Emscripten yükleme bitince setStatus('') çağırır.
Module.setStatus = function (metin) {
  if (metin) sonDurum = metin; else { bitti = !hataVar; clearTimeout(zamanAsimi); }
  if (hataVar) return;
  kutu.style.display = metin ? "flex" : "none";
  var m = /Downloading data\.\.\. \((\d+)\/(\d+)\)/.exec(metin || "");
  if (m && +m[2] > 0) kutu.textContent = "Yükleniyor %" + Math.floor(100 * m[1] / m[2]);
};

Module.onAbort = function (neden) { hataGoster("Uygulama durdu (abort).", neden); };
var eskiErr = Module.printErr || console.error.bind(console);
Module.printErr = function () {
  var s = Array.prototype.join.call(arguments, " ");
  if (/abort|error|failed|RuntimeError/i.test(s)) hataGoster("Yükleme hatası.", s);
  eskiErr(s);
};
window.addEventListener("error", function (e) { hataGoster("Beklenmeyen hata.", e.message); });
window.addEventListener("unhandledrejection", function (e) {
  hataGoster("Beklenmeyen hata.", e.reason && (e.reason.message || e.reason));
});

if (typeof WebAssembly === "undefined") {
  hataGoster("Bu tarayıcı WebAssembly desteklemiyor");
} else {
  // Ayrı canvas: asıl canvas'a farklı bağlam öznitelikleriyle erken getContext yapmayalım.
  var c = document.createElement("canvas");
  if (!c.getContext("webgl") && !c.getContext("experimental-webgl")) hataGoster("WebGL kapalı ya da desteklenmiyor");
}

var zamanAsimi = setTimeout(function () {
  if (bitti || hataVar) return;
  kutu.style.pointerEvents = "auto";
  kutu.style.userSelect = "text";
  kutu.textContent = "Yükleme uzun sürdü. Sayfayı yenileyin; sürerse tarayıcı ve cihaz adını bildirin.\n" + sonDurum;
  kutu.style.whiteSpace = "pre-wrap";
  kutu.style.textAlign = "center";
}, 25000);
