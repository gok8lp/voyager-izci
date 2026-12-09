#ifndef CIZIM_CISIM_H
#define CIZIM_CISIM_H

#include "raylib.h"

void cisim_baslat(void);   /* shader + dokular yüklenir; InitWindow'dan sonra bir kez */
void cisim_kapat(void);
void gunes_ciz(float yaricap, Camera3D kamera);                    /* orijinde */
void gezegen_ciz(int gezegen, Vector3 konum, float yaricap, float donus_derece);

#endif
