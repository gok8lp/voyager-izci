#include "olcek.h"
#include <math.h>

#define DOGRUSAL_KATSAYI 0.15  /* ekran birimi / AU */

Vector3 olcek_konum(Konum k, int logaritmik)
{
    double f = DOGRUSAL_KATSAYI;
    if (logaritmik) {
        double r = sqrt(k.x * k.x + k.y * k.y + k.z * k.z);
        f = (r > 1e-12) ? 10.0 * log10(1.0 + r / 0.3) / r : 0.0;
    }
    return (Vector3){(float)(k.x * f), (float)(k.z * f), (float)(k.y * f)};
}
