// Sayfa betiği: index.js'i kendisi indirir ve ekler (satır içi script yok, CSP). Tanı satırlarını #tani'ya yazar.
(function () {
var tani = {}, baslangic = Date.now();
window.voyagerAsama = "aşama 1";
window.voyagerTani = function (anahtar, metin) {
  tani[anahtar] = metin;
  if (/^[ad][1-4]$/.test(anahtar)) window.voyagerAsama = metin;
  var el = document.getElementById("tani");
  if (el) el.textContent = Object.keys(tani).sort().map(function (k) { return tani[k]; }).join("\n");
};
var t = window.voyagerTani;
t("a1", "aşama 1: sayfa betiği çalıştı");
var gl = document.createElement("canvas"); // asıl canvas'a dokunmamak için ayrı canvas
var glVar = !!(gl.getContext("webgl") || gl.getContext("experimental-webgl"));
t("b0", (navigator.userAgent || "").slice(0, 120));
t("b1", "WebAssembly: " + (typeof WebAssembly !== "undefined" ? "var" : "YOK") + ", WebGL: " + (glVar ? "var" : "YOK"));
// Süre sayacı; kabuk.js yükleme bitince voyagerSayacDur çağırır.
var sayac = setInterval(function () { t("a0", "geçen " + Math.floor((Date.now() - baslangic) / 1000) + " sn"); }, 1000);
t("a0", "geçen 0 sn");
window.voyagerSayacDur = function () { clearInterval(sayac); };
// Yalnız aynı kökenli betik hataları (Cloudflare analitiği vb. zararsız, raporlanmaz).
window.addEventListener("error", function (e) {
  if (e.target && e.target.src && e.target.src.indexOf(location.origin + "/") === 0) t("a9", "yüklenemedi: " + e.target.src.split("/").pop());
}, true);

function betikEkle(not) {
  var s = document.createElement("script");
  s.src = "index.js";
  s.onload = function () { t("e2", "index.js betiği yüklendi" + not); };
  s.onerror = function () { t("e2", "index.js betiği HATA (onerror)" + not); };
  document.body.appendChild(s);
}
t("e0", "index.js indiriliyor");
fetch("index.js", { cache: "no-cache" }).then(function (r) {
  var durum = "HTTP " + r.status;
  if (!r.ok || !r.body) throw new Error(durum + (r.body ? "" : " (gövde okunamadı)"));
  var oku = r.body.getReader(), bayt = 0;
  return (function don() {
    return oku.read().then(function (s) {
      if (s.done) return;
      bayt += s.value.length;
      t("e0", "index.js indiriliyor " + Math.round(bayt / 1024) + " KB (" + durum + ")");
      return don();
    });
  })().then(function () {
    t("e0", "index.js indirildi " + Math.round(bayt / 1024) + " KB (" + durum + ")");
    betikEkle("");
  });
}).catch(function (h) {
  t("e1", "fetch hatası: " + (h && h.message || h) + " (yedek yol: doğrudan betik)");
  betikEkle(" (yedek yol)");
});
setTimeout(function () {
  if (window.__voyagerJs) return;
  t("a2", "index.js 45 sn içinde çalışmadı; takıldığı aşama: " + window.voyagerAsama);
}, 45000);
})();
