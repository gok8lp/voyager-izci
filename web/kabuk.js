// --pre-js ile gömülür; satır içi script yok (CSP script-src 'self').
Module.canvas = document.getElementById("canvas");
// Emscripten yükleme bitince setStatus('') çağırır.
Module.setStatus = function (metin) {
  document.getElementById("yukleniyor").style.display = metin ? "flex" : "none";
};
