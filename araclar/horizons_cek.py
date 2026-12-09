#!/usr/bin/env python3
"""JPL Horizons'tan Voyager 1 vektörlerini çekip src/voyager_veri.c üretir (yalnız stdlib)."""
import sys, urllib.parse, urllib.request, datetime, os

API = "https://ssd.jpl.nasa.gov/api/horizons.api"
ISTEK_BITIS = "2035-01-01"  # Horizons sınırı varsa betik geri çekilir


def cek(baslangic, bitis, adim):
    q = {"format": "text", "COMMAND": "'-31'", "EPHEM_TYPE": "VECTORS", "CENTER": "'500@10'",
         "REF_PLANE": "ECLIPTIC", "REF_SYSTEM": "ICRF", "OUT_UNITS": "AU-D", "VEC_TABLE": "2",
         "CSV_FORMAT": "YES", "START_TIME": f"'{baslangic}'", "STOP_TIME": f"'{bitis}'",
         "STEP_SIZE": f"'{adim}'"}
    url = API + "?" + urllib.parse.urlencode(q)
    return urllib.request.urlopen(url, timeout=120).read().decode()


def ayikla(metin):
    if "$$SOE" not in metin:
        raise ValueError(metin[-600:])
    govde = metin.split("$$SOE")[1].split("$$EOE")[0].strip().splitlines()
    sonuc = []
    for satir in govde:
        a = [s.strip() for s in satir.split(",")]
        sonuc.append([float(a[0])] + [float(v) for v in a[2:8]])
    return sonuc


def sinir_bul(baslangic):
    """Istenen bitişten geriye yıl yıl iner, Horizons'un kabul ettiği son tarihi bulur."""
    yil = int(ISTEK_BITIS[:4])
    while yil > 1982:
        try:
            return f"{yil}-01-01", ayikla(cek(baslangic, f"{yil}-01-01", "30 d"))
        except Exception as hata:
            print(f"{yil} olmadı: {str(hata)[:120]!r}", file=sys.stderr)
            yil -= 1
    raise SystemExit("Horizons veri vermedi")


def main():
    erken = ayikla(cek("1977-09-06", "1981-01-01", "1 d"))
    bitis, gec = sinir_bul("1981-01-01")
    kayitlar = erken[:-1] + gec  # 1981-01-01 çift gelmesin
    yol = os.path.join(os.path.dirname(__file__), "..", "src", "voyager_veri.c")
    with open(yol, "w") as f:
        f.write(f"/* Üretilmiş veri: JPL Horizons, Voyager 1 (-31), Güneş merkezli ({'500@10'}), ecliptic ICRF, AU ve AU/gün.\n"
                f"   Üreten: araclar/horizons_cek.py, {datetime.date.today()}. Elle düzenleme. Son tarih istek: {bitis}. */\n"
                '#include "voyager_veri.h"\n\n'
                f"const int voyager_kayit_sayisi = {len(kayitlar)};\n"
                "const VoyagerKayit voyager_kayitlari[] = {\n")
        for k in kayitlar:
            f.write("{%.6f,%.12e,%.12e,%.12e,%.12e,%.12e,%.12e},\n" % tuple(k))
        f.write("};\n")
    print(len(kayitlar), "kayıt, son istek", bitis, "son jd", kayitlar[-1][0])


main()
