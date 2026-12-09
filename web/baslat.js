// index.js'ten ÖNCE yüklenir (async değil); satır içi script yok (CSP). Tanı satırlarını #tani'ya yazar.
(function () {
var tani = {};
window.voyagerTani = function (anahtar, metin) {
  tani[anahtar] = metin;
  var el = document.getElementById("tani");
  if (el) el.textContent = Object.keys(tani).sort().map(function (k) { return tani[k]; }).join("\n");
};
var t = window.voyagerTani;
t("a1", "aşama 1: sayfa betiği çalıştı");
var gl = document.createElement("canvas"); // asıl canvas'a dokunmamak için ayrı canvas
var glVar = !!(gl.getContext("webgl") || gl.getContext("experimental-webgl"));
t("b0", (navigator.userAgent || "").slice(0, 120));
t("b1", "WebAssembly: " + (typeof WebAssembly !== "undefined" ? "var" : "YOK") + ", WebGL: " + (glVar ? "var" : "YOK"));
// Betik dosyası yüklenemezse (ağ/engel) error olayı pencereye yakalama aşamasında gelir.
window.addEventListener("error", function (e) {
  if (e.target && e.target.src) t("a9", "yüklenemedi: " + e.target.src.split("/").pop());
}, true);
setTimeout(function () {
  if (!window.__voyagerJs) t("a2", "index.js yüklenemedi ya da çalışmadı");
}, 12000);
})();
