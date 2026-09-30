#include "ctx.h"
#include "zako.h"

typedef struct Unaligned8 {
    char b[8];
} Unaligned8;

typedef struct Obj {
    char pad[0x60];
    Unaligned8 unk60;
} Obj;

extern void ZakoAI_Type56_SatelliteOrbit_8013DDAC(Obj *a, Zako *b);

void ZakoAI_Type56_SatelliteFollow_8013DF10(Obj *a, Zako *b) {
    ZakoAI_Type56_SatelliteOrbit_8013DDAC(a, b);
    a->unk60 = *(Unaligned8 *)&b->dir;
}
