#include "ctx.h"
#include "amusec1boss.h"
#include "zako.h"

typedef struct Unaligned8 {
    char b[8];
} Unaligned8;

extern void ZakoAI_Type56_SatelliteOrbit_8013DDAC(Type56Satellite *a, Zako *b);

void ZakoAI_Type56_SatelliteFollow_8013DF10(Type56Satellite *a, Zako *b) {
    ZakoAI_Type56_SatelliteOrbit_8013DDAC(a, b);
    *(Unaligned8 *)&a->dir = *(Unaligned8 *)&b->dir;
}
