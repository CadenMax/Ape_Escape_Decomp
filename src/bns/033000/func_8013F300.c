#include "ctx.h"

typedef struct Unk74 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk74;

typedef struct Obj8013F300 {
    char pad0[0x24];
    s32 unk24;
    u16 unk28;
    s16 unk2A;
    s32 unk2C;
    char pad30[0x44];
    Unk74 *unk74;
} Obj8013F300;

typedef struct Vec8013F300 {
    s16 x;
    s16 y;
    s16 z;
} Vec8013F300;

void func_8013F300(Obj8013F300 *arg0, Vec8013F300 *arg1) {
    Unk74 *temp;

    temp = arg0->unk74;
    arg1->x = (arg0->unk24 + (temp->unk0 * 2)) / 3;
    arg1->y = arg0->unk28 - 0x1A4;
    arg1->z = (arg0->unk2C + (temp->unk4 * 2)) / 3;
}
