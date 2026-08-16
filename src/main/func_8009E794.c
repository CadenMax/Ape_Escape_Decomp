#include "ctx.h"

typedef struct UnkA0 {
    u8 pad0[0xE];
    u8 unkE;
} UnkA0;

typedef struct UnkA8 {
    u8 unk0;
    u8 unk1;
} UnkA8;

typedef struct UnkB0 {
    u8 pad0[0xA];
    u8 unkA;
    u8 unkB;
} UnkB0;

typedef struct Unk5B80 {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0x11C];
} Unk5B80;

extern UnkA0 *D_800B4EA0;
extern UnkA8 *D_800B4EA8;
extern UnkB0 *D_800B4EB0;
extern Unk5B80 D_800F5B80[];
extern u8 *D_800E1920;
extern u8 D_800B4250[];

u16 func_8009E794(u8 arg0, u8 arg1, u8 arg2) {
    Unk5B80 *p;
    s32 temp;
    s16 tmp;
    u16 val;

    p = D_800F5B80;
    p += arg0;
    temp = D_800B4EA0->unkE * D_800B4EA8->unk1 *
           D_800E1920[p->unk3 + 2] * D_800B4EB0->unkB;
    tmp = ((temp >> 14) * D_800B4250[arg2 + ((arg1 >> 1) & 0x7E)]) >> 7;
    val = tmp;
    if (D_800B4EB0->unkA != 0) {
        val = (tmp >> 7) | (D_800B4EB0->unkA << 8);
    }
    return val;
}
