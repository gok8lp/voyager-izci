/* Prosedürel dokular (dosya yok). Her çağrı yeni bir GPU dokusu üretir; çağıran UnloadTexture eder. */
#ifndef DOKU_H
#define DOKU_H

#include "raylib.h"

Texture2D doku_gezegen(int gezegen);  /* 256x128 eşkenar dikdörtgen */
Texture2D doku_gunes(void);           /* 128x128 disk, kenarda koyulaşan (limb darkening) */
Texture2D doku_korona(void);          /* 128x128 yumuşak radyal gradyan, alfa'lı */
Texture2D doku_halka(void);           /* 128x128, u = iç kenardan dış kenara */

#endif
