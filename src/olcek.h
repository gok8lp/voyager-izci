#ifndef OLCEK_H
#define OLCEK_H

#include "raylib.h"
#include "vektor.h"

/* AU cinsinden Güneş merkezli konumu ekran uzayına çevirir (x, z=ekliptik y, y=ekliptik z). */
Vector3 olcek_konum(Konum k, int logaritmik);

#endif
