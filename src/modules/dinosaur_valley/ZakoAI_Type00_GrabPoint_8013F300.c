#include "ctx.h"
#include "zako.h"

typedef struct Unk74 {
    s16 x;                              // attach point x
    s16 y;                              // attach point y
    s16 z;                              // attach point z
} Unk74;

typedef struct Vec8013F300 {
    s16 x;
    s16 y;
    s16 z;
} Vec8013F300;

void ZakoAI_Type00_GrabPoint_8013F300(Zako *z, Vec8013F300 *out) {
    Unk74 *att;

    att = (Unk74 *)z->attach0;
    out->x = (z->posX + (att->x * 2)) / 3;
    out->y = z->posY - 0x1A4;
    out->z = (z->posZ + (att->z * 2)) / 3;
}
