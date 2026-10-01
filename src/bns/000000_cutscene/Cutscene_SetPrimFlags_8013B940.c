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

s32 Cutscene_SetPrimFlags_8013B940(Prim *prims, s32 n, PrimSet *flags) {
    s32 i;
    Prim *p;

    p = prims;
    i = 0;
    if (n > 0) {
        do {
            if (flags->unk3 & 1) {
                p->unk3 = (p->unk3 & 0xFD) | (flags->unk0 << 1);
            }
            if (flags->unk3 & 2) {
                p->unk2 = (p->unk2 & 0xE7) | (flags->unk2 << 3);
                if (p->unk3 & 4) {
                    p->unk12 = (p->unk12 & 0xFF9F) | (flags->unk2 << 5);
                }
            }
            if (flags->unk3 & 4) {
                p->unk3 = flags->unk1 | (p->unk3 & 0xFE);
            }
            i++;
            p = (Prim *)((u8 *)p + p->unk1 * 4);
        } while (i < n);
    }
    return 0;
}
