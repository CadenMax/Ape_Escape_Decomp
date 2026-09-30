#include "ctx.h"

typedef struct Prim {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[14];
    u16 unk12;
} Prim;

typedef struct PrimSet {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} PrimSet;

s32 Cutscene_SetPrimFlags_8013B940(Prim *arg0, s32 arg1, PrimSet *arg2) {
    s32 i;
    Prim *p;

    p = arg0;
    i = 0;
    if (arg1 > 0) {
        do {
            if (arg2->unk3 & 1) {
                p->unk3 = (p->unk3 & 0xFD) | (arg2->unk0 << 1);
            }
            if (arg2->unk3 & 2) {
                p->unk2 = (p->unk2 & 0xE7) | (arg2->unk2 << 3);
                if (p->unk3 & 4) {
                    p->unk12 = (p->unk12 & 0xFF9F) | (arg2->unk2 << 5);
                }
            }
            if (arg2->unk3 & 4) {
                p->unk3 = arg2->unk1 | (p->unk3 & 0xFE);
            }
            i++;
            p = (Prim *)((u8 *)p + p->unk1 * 4);
        } while (i < arg1);
    }
    return 0;
}
