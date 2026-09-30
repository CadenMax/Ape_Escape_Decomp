#include "ctx.h"

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[0x3A6];
    u8 *unk3B0;
    s16 unk3B4;
    u8 pad3B6[2];
    u16 *unk3B8;
    s16 unk3BC;
} Obj;

extern u8 *D_800BCE80_anims;

void Boxing_StartAnimScript_8010A3CC(Obj *o, u16 *p) {
    u16 flags;
    s16 v;

    flags = *p++;
    if (flags & 1) {
        o->unk2 = *p++;
    }
    if (flags & 2) {
        o->unk4 = *p++;
    }
    if (flags & 4) {
        o->unk6 = *p++;
    }
    if (flags & 8) {
        o->unk8 = *p++;
    }
    o->unk3B8 = p;
    o->unk3B4 = 0;
    o->unk3BC = 0;
    v = *o->unk3B8++;
    while (v < 0) {
        switch (v & 0xFF00) {
        default:
            o->unk3B8 += v;
            break;
        case 0x8100:
            o->unk3B8 -= 2;
            return;
        case 0x8000:
            o->unk3BC = v & 0xFF;
            break;
        }
        v = *o->unk3B8++;
    }
    o->unk3B0 = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[v];
}
