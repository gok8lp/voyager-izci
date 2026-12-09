#ifndef OLAYLAR_H
#define OLAYLAR_H
typedef struct { double jd; const char *ad; const char *aciklama; } Olay;
int         olay_sayisi(void);
const Olay *olay(int i);
#endif
