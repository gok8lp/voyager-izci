#ifndef VOYAGER_VERI_H
#define VOYAGER_VERI_H
typedef struct { double jd, x, y, z, vx, vy, vz; } VoyagerKayit;
extern const VoyagerKayit voyager_kayitlari[];
extern const int voyager_kayit_sayisi;
#endif
