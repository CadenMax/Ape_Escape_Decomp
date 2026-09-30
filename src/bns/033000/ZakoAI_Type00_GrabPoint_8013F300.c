#include "ctx.h"
#include "zako.h"

typedef struct Unk74 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk74;

typedef struct Vec8013F300 {
    s16 x;
    s16 y;
    s16 z;
} Vec8013F300;

void ZakoAI_Type00_GrabPoint_8013F300(Zako *arg0, Vec8013F300 *arg1) {
    Unk74 *temp;

    temp = (Unk74 *)arg0->attach0;
    arg1->x = (arg0->posX + (temp->unk0 * 2)) / 3;
    arg1->y = arg0->posY - 0x1A4;
    arg1->z = (arg0->posZ + (temp->unk4 * 2)) / 3;
}
